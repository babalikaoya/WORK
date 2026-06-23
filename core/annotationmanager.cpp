#include "core/annotationmanager.h"
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QFileInfo>
#include <QImage>
#include <QRegularExpression>
#include <QDebug>

AnnotationManager::AnnotationManager(QObject *parent) : QObject(parent) {}

int AnnotationManager::createDataset(const QString &name, const QString &path)
{
    int id = DatabaseManager::instance().createDataset(name, path);
    if (id > 0) {
        DatabaseManager::instance().addCategory(id, "helmet", "#FF4444");
        DatabaseManager::instance().addCategory(id, "person", "#44FF44");
        DatabaseManager::instance().addCategory(id, "no_helmet", "#4488FF");
    }
    return id;
}

bool AnnotationManager::deleteDataset(int datasetId) { return DatabaseManager::instance().deleteDataset(datasetId); }
QList<DatasetInfo> AnnotationManager::datasets() const { return DatabaseManager::instance().loadDatasets(); }

void AnnotationManager::setCurrentDataset(int datasetId)
{
    m_currentDatasetId = datasetId;
    m_images = DatabaseManager::instance().loadImages(datasetId);
    m_currentImageIndex = -1;
    emit datasetChanged();
    emit categoriesChanged();
    if (!m_images.isEmpty()) setCurrentImageIndex(0);
}

bool AnnotationManager::importImages(const QStringList &filePaths)
{
    if (m_currentDatasetId < 0) {
        emit statusMessage("错误: 未选择数据集，请先新建或选择一个数据集");
        return false;
    }
    auto &db = DatabaseManager::instance();
    if (!db.isConnected()) {
        emit statusMessage("错误: 数据库未连接，请检查 MySQL 配置");
        return false;
    }
    int added = 0;
    for (const QString &src : filePaths) {
        QImage img(src);
        if (img.isNull()) {
            qWarning() << "Skipping invalid image:" << src;
            continue;
        }
        int id = db.addImage(m_currentDatasetId, src, img.width(), img.height());
        if (id > 0) added++;
    }
    if (added == 0) {
        emit statusMessage(QString("导入失败: 未添加任何图像（共 %1 个文件）").arg(filePaths.size()));
        return false;
    }
    m_images = db.loadImages(m_currentDatasetId);
    emit statusMessage(QString("成功导入 %1/%2 张图像").arg(added).arg(filePaths.size()));
    emit datasetChanged();
    return true;
}

QList<ImageInfo> AnnotationManager::imageList() const { return m_images; }

bool AnnotationManager::setCurrentImageIndex(int index)
{
    if (index < 0 || index >= m_images.size()) return false;
    m_currentImageIndex = index;
    m_annotations = DatabaseManager::instance().loadAnnotations(m_images[index].id);
    m_undoStack.clear(); m_redoStack.clear();
    emit imageChanged(m_images[index]);
    emit annotationsChanged();
    emit undoStateChanged(false, false);
    return true;
}

int AnnotationManager::currentImageIndex() const { return m_currentImageIndex; }
ImageInfo AnnotationManager::currentImageInfo() const
{
    if (m_currentImageIndex >= 0 && m_currentImageIndex < m_images.size())
        return m_images[m_currentImageIndex];
    return ImageInfo();
}

int AnnotationManager::addCategory(const QString &name, const QString &color)
{
    if (m_currentDatasetId < 0) return -1;
    int id = DatabaseManager::instance().addCategory(m_currentDatasetId, name, color);
    emit categoriesChanged();
    return id;
}

bool AnnotationManager::deleteCategory(int categoryId)
{
    bool ok = DatabaseManager::instance().deleteCategory(categoryId);
    emit categoriesChanged();
    return ok;
}

QList<CategoryInfo> AnnotationManager::categories() const
{
    if (m_currentDatasetId < 0) return {};
    return DatabaseManager::instance().loadCategories(m_currentDatasetId);
}

void AnnotationManager::setCurrentCategory(int index) { m_currentCategoryIndex = index; }

int AnnotationManager::currentCategoryId() const
{
    auto cats = categories();
    if (m_currentCategoryIndex >= 0 && m_currentCategoryIndex < cats.size())
        return cats[m_currentCategoryIndex].id;
    return 0;
}

void AnnotationManager::addBox(const QRectF &pixelRect, int categoryId)
{
    ImageInfo info = currentImageInfo();
    if (info.id == 0) return;
    AnnotationInfo ann = toAnnotationInfo(pixelRect, categoryId);
    ann.imageId = info.id;
    int dbId = DatabaseManager::instance().addAnnotation(info.id, categoryId, ann.x, ann.y, ann.w, ann.h);
    ann.id = dbId;
    m_annotations.append(ann);
    syncYoloTxt(info.filename, m_annotations);
    AnnotationCommand cmd;
    cmd.type = AnnotationCommand::AddBox; cmd.imageId = info.id;
    cmd.boxDbId = dbId; cmd.boxIndex = m_annotations.size() - 1;
    pushUndo(cmd);
    emit annotationsChanged();
}

void AnnotationManager::deleteBox(int boxIndex)
{
    if (boxIndex < 0 || boxIndex >= m_annotations.size()) return;
    AnnotationInfo ann = m_annotations[boxIndex];
    AnnotationCommand cmd;
    cmd.type = AnnotationCommand::DeleteBox; cmd.imageId = ann.imageId;
    cmd.boxDbId = ann.id; cmd.boxIndex = boxIndex;
    cmd.oldCategoryId = ann.categoryId;
    cmd.oldRect = ann.pixelRect(currentImageInfo().width, currentImageInfo().height);
    DatabaseManager::instance().deleteAnnotation(ann.id);
    m_annotations.removeAt(boxIndex);
    syncYoloTxt(currentImageInfo().filename, m_annotations);
    pushUndo(cmd);
    emit annotationsChanged();
}

void AnnotationManager::modifyBox(int boxIndex, const QRectF &pixelRect)
{
    if (boxIndex < 0 || boxIndex >= m_annotations.size()) return;
    AnnotationInfo &ann = m_annotations[boxIndex];
    ImageInfo info = currentImageInfo();
    AnnotationCommand cmd;
    cmd.type = AnnotationCommand::ModifyBox; cmd.imageId = ann.imageId;
    cmd.boxDbId = ann.id; cmd.boxIndex = boxIndex;
    cmd.oldRect = ann.pixelRect(info.width, info.height);
    cmd.newRect = pixelRect;
    cmd.oldCategoryId = ann.categoryId; cmd.newCategoryId = ann.categoryId;
    AnnotationInfo newAnn = toAnnotationInfo(pixelRect, ann.categoryId);
    ann.x = newAnn.x; ann.y = newAnn.y; ann.w = newAnn.w; ann.h = newAnn.h;
    DatabaseManager::instance().updateAnnotation(ann.id, ann.categoryId, ann.x, ann.y, ann.w, ann.h);
    syncYoloTxt(info.filename, m_annotations);
    pushUndo(cmd);
    emit annotationsChanged();
}

void AnnotationManager::changeBoxCategory(int boxIndex, int newCategoryId)
{
    if (boxIndex < 0 || boxIndex >= m_annotations.size()) return;
    AnnotationInfo &ann = m_annotations[boxIndex];
    int oldCat = ann.categoryId;
    ann.categoryId = newCategoryId;
    DatabaseManager::instance().updateAnnotation(ann.id, newCategoryId, ann.x, ann.y, ann.w, ann.h);
    syncYoloTxt(currentImageInfo().filename, m_annotations);
    AnnotationCommand cmd;
    cmd.type = AnnotationCommand::ChangeCategory; cmd.imageId = ann.imageId;
    cmd.boxDbId = ann.id; cmd.boxIndex = boxIndex;
    cmd.oldCategoryId = oldCat; cmd.newCategoryId = newCategoryId;
    pushUndo(cmd);
    emit annotationsChanged();
}

QList<AnnotationInfo> AnnotationManager::annotations() const { return m_annotations; }
bool AnnotationManager::canUndo() const { return !m_undoStack.isEmpty(); }
bool AnnotationManager::canRedo() const { return !m_redoStack.isEmpty(); }

void AnnotationManager::undo()
{
    if (m_undoStack.isEmpty()) return;
    AnnotationCommand cmd = m_undoStack.pop();
    m_redoStack.push(cmd);
    switch (cmd.type) {
    case AnnotationCommand::AddBox:
        DatabaseManager::instance().deleteAnnotation(cmd.boxDbId);
        m_annotations.removeAt(cmd.boxIndex);
        break;
    case AnnotationCommand::DeleteBox: {
        int dbId = DatabaseManager::instance().addAnnotation(
            cmd.imageId, cmd.oldCategoryId, cmd.oldRect.x(), cmd.oldRect.y(),
            cmd.oldRect.width(), cmd.oldRect.height());
        AnnotationInfo ann;
        ann.id = dbId; ann.imageId = cmd.imageId; ann.categoryId = cmd.oldCategoryId;
        ann.x = cmd.oldRect.x(); ann.y = cmd.oldRect.y();
        ann.w = cmd.oldRect.width(); ann.h = cmd.oldRect.height();
        m_annotations.insert(cmd.boxIndex, ann);
        break;
    }
    case AnnotationCommand::ModifyBox:
        m_annotations[cmd.boxIndex].x = cmd.oldRect.x();
        m_annotations[cmd.boxIndex].y = cmd.oldRect.y();
        m_annotations[cmd.boxIndex].w = cmd.oldRect.width();
        m_annotations[cmd.boxIndex].h = cmd.oldRect.height();
        DatabaseManager::instance().updateAnnotation(cmd.boxDbId, cmd.oldCategoryId,
            cmd.oldRect.x(), cmd.oldRect.y(), cmd.oldRect.width(), cmd.oldRect.height());
        break;
    case AnnotationCommand::ChangeCategory:
        m_annotations[cmd.boxIndex].categoryId = cmd.oldCategoryId;
        DatabaseManager::instance().updateAnnotation(cmd.boxDbId, cmd.oldCategoryId,
            m_annotations[cmd.boxIndex].x, m_annotations[cmd.boxIndex].y,
            m_annotations[cmd.boxIndex].w, m_annotations[cmd.boxIndex].h);
        break;
    }
    syncYoloTxt(currentImageInfo().filename, m_annotations);
    emit undoStateChanged(!m_undoStack.isEmpty(), !m_redoStack.isEmpty());
    emit annotationsChanged();
}

void AnnotationManager::redo()
{
    if (m_redoStack.isEmpty()) return;
    AnnotationCommand cmd = m_redoStack.pop();
    switch (cmd.type) {
    case AnnotationCommand::AddBox:
        addBox(cmd.newRect.isValid() ? cmd.newRect : cmd.oldRect,
               cmd.newCategoryId ? cmd.newCategoryId : cmd.oldCategoryId);
        break;
    case AnnotationCommand::DeleteBox: deleteBox(cmd.boxIndex); break;
    case AnnotationCommand::ModifyBox: modifyBox(cmd.boxIndex, cmd.newRect); break;
    case AnnotationCommand::ChangeCategory: changeBoxCategory(cmd.boxIndex, cmd.newCategoryId); break;
    }
    m_undoStack.pop(); // 移除 undo/redo 的冗余压栈
    emit undoStateChanged(!m_undoStack.isEmpty(), !m_redoStack.isEmpty());
}

bool AnnotationManager::exportYOLOFormat(const QString &exportDir, double trainRatio)
{
    if (m_images.isEmpty()) return false;
    QDir dir(exportDir);
    dir.mkpath("images/train"); dir.mkpath("images/val");
    dir.mkpath("labels/train"); dir.mkpath("labels/val");
    int trainCount = qMax(1, (int)(m_images.size() * trainRatio));
    for (int i = 0; i < m_images.size(); ++i) {
        const ImageInfo &img = m_images[i];
        QString subset = (i < trainCount) ? "train" : "val";
        QString imgName = QFileInfo(img.filename).fileName();
        QFile::copy(img.filename, dir.path() + "/images/" + subset + "/" + imgName);
        QString txtPath = img.filename;
        txtPath.replace(QRegularExpression("\\.[^.]+$"), ".txt");
        if (QFile::exists(txtPath))
            QFile::copy(txtPath, dir.path() + "/labels/" + subset + "/"
                        + QFileInfo(img.filename).completeBaseName() + ".txt");
    }
    QFile yamlFile(dir.path() + "/data.yaml");
    if (yamlFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&yamlFile);
        QString absPath = QDir::fromNativeSeparators(dir.absolutePath());
        out << "path: " << absPath << "\ntrain: images/train\nval: images/val\n";
        out << "nc: " << categories().size() << "\nnames: [";
        auto cats = categories();
        for (int j = 0; j < cats.size(); ++j) {
            if (j > 0) out << ", ";
            out << "'" << cats[j].name << "'";
        }
        out << "]\n";
    }
    emit statusMessage(QString("导出完成: 训练集 %1 张, 验证集 %2 张").arg(trainCount).arg(m_images.size() - trainCount));
    return true;
}

bool AnnotationManager::saveAnnotationsToDb(int)
{
    emit statusMessage("标注已保存");
    return true;
}

void AnnotationManager::pushUndo(const AnnotationCommand &cmd)
{
    m_undoStack.push(cmd);
    m_redoStack.clear();
    if (m_undoStack.size() > MAX_UNDO) m_undoStack.removeFirst();
    emit undoStateChanged(!m_undoStack.isEmpty(), !m_redoStack.isEmpty());
}

AnnotationInfo AnnotationManager::toAnnotationInfo(const QRectF &pixelRect, int categoryId) const
{
    ImageInfo info = currentImageInfo();
    AnnotationInfo ann;
    ann.categoryId = categoryId;
    ann.w = pixelRect.width() / info.width;
    ann.h = pixelRect.height() / info.height;
    ann.x = (pixelRect.x() + pixelRect.width() / 2.0) / info.width;
    ann.y = (pixelRect.y() + pixelRect.height() / 2.0) / info.height;
    ann.x = qBound(0.0f, ann.x, 1.0f); ann.y = qBound(0.0f, ann.y, 1.0f);
    ann.w = qBound(0.0f, ann.w, 1.0f); ann.h = qBound(0.0f, ann.h, 1.0f);
    return ann;
}

void AnnotationManager::syncYoloTxt(const QString &imagePath, const QList<AnnotationInfo> &anns)
{
    if (imagePath.isEmpty()) return;
    QString txtPath = imagePath;
    txtPath.replace(QRegularExpression("\\.[^.]+$"), ".txt");
    QFile file(txtPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream stream(&file);
    auto cats = categories();
    for (const auto &a : anns) {
        int clsIdx = 0;
        for (int i = 0; i < cats.size(); ++i)
            if (cats[i].id == a.categoryId) { clsIdx = i; break; }
        stream << clsIdx << " "
               << QString::number(a.x, 'f', 6) << " "
               << QString::number(a.y, 'f', 6) << " "
               << QString::number(a.w, 'f', 6) << " "
               << QString::number(a.h, 'f', 6) << "\n";
    }
}
