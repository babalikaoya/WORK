#include "annotatewidget.h"
#include "ui_annotatewidget.h"
#include "widgets/imageviewer.h"
#include "widgets/annotationrectitem.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QColorDialog>
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QKeyEvent>
#include <QGraphicsView>
#include <QDebug>

AnnotateWidget::AnnotateWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AnnotateWidget)
{
    ui->setupUi(this);

    // 创建 ImageViewer，替换旧的 QGraphicsView
    m_viewer = new ImageViewer(this);
    m_viewer->setMinimumSize(640, 480);

    // 隐藏旧的占位 graphicsView，替换为新viewer
    if (ui->graphicsView) {
        ui->graphicsView->hide();
        QLayout *lay = ui->graphicsView->parentWidget() ? ui->graphicsView->parentWidget()->layout() : nullptr;
        if (lay) {
            lay->replaceWidget(ui->graphicsView, m_viewer);
            ui->graphicsView->deleteLater();
            ui->graphicsView = nullptr;
        } else {
            // 兜底：直接添加到主布局
            QHBoxLayout *mainLay = qobject_cast<QHBoxLayout*>(this->layout());
            if (mainLay) mainLay->addWidget(m_viewer, 1);
        }
    }

    // 默认类别
    m_categories << "helmet" << "person" << "no_helmet";
    refreshClassList();

    // Viewer 信号
    connect(m_viewer, &ImageViewer::boxCreated,
            this, &AnnotateWidget::onViewerBoxCreated);
    connect(m_viewer, &ImageViewer::boxModified,
            this, &AnnotateWidget::onViewerBoxModified);
    connect(m_viewer, &ImageViewer::boxSelected,
            this, &AnnotateWidget::onViewerBoxSelected);
    connect(m_viewer, &ImageViewer::mousePositionChanged, this, [=](const QPointF &pos) {
        ui->lblCoords->setText(QString("坐标: (%1, %2) | 缩放: %3%")
            .arg((int)pos.x()).arg((int)pos.y())
            .arg((int)(m_viewer->currentZoom() * 100)));
    });

    // 连接撤销/重做按钮
    connect(ui->btnUndo, &QPushButton::clicked, this, &AnnotateWidget::on_btnUndo_clicked);
    connect(ui->btnRedo, &QPushButton::clicked, this, &AnnotateWidget::on_btnRedo_clicked);
    updateUndoButtons();

    // 隐藏不需要的数据库相关控件
    ui->comboDataset->hide();
    ui->btnNewDataset->hide();
    ui->btnDeleteDataset->hide();
    ui->labelDataset->hide();

    // 把"导入图像"按钮改为"打开文件夹"
    ui->btnImportImages->setText("📁 打开图片文件夹");

    ui->lblStatus->setText("就绪 — 点击\"打开图片文件夹\"开始标注");
}

AnnotateWidget::~AnnotateWidget()
{
    // 退出前保存当前图片的标注
    saveAnnotationsToTxt();
    delete ui;
}

ImageViewer* AnnotateWidget::imageViewer() const { return m_viewer; }

// -------------------- 文件夹操作 --------------------

void AnnotateWidget::on_btnImportImages_clicked()
{
    on_btnOpenFolder_clicked();
}

void AnnotateWidget::on_btnOpenFolder_clicked()
{
    QString folder = QFileDialog::getExistingDirectory(this, "选择图片文件夹");
    if (folder.isEmpty()) return;
    openFolder(folder);
}

void AnnotateWidget::openFolder(const QString &path)
{
    // 保存当前图片标注
    saveAnnotationsToTxt();

    m_folderPath = path;
    QDir dir(path);
    m_imageFiles = dir.entryList(
        QStringList() << "*.jpg" << "*.jpeg" << "*.png" << "*.bmp",
        QDir::Files, QDir::Name);

    if (m_imageFiles.isEmpty()) {
        QMessageBox::warning(this, "提示", "文件夹中没有图片文件 (.jpg/.jpeg/.png/.bmp)");
        return;
    }

    // 转换为完整路径
    for (int i = 0; i < m_imageFiles.size(); ++i) {
        m_imageFiles[i] = dir.absoluteFilePath(m_imageFiles[i]);
    }

    // 填充列表
    ui->listImages->clear();
    for (const QString &f : m_imageFiles) {
        ui->listImages->addItem(QFileInfo(f).fileName());
    }

    m_currentIndex = 0;
    if (ui->listImages->count() > 0) {
        ui->listImages->setCurrentRow(0);
        loadImage(0);
    }

    ui->lblStatus->setText(QString("已加载 %1 张图片 — %2")
        .arg(m_imageFiles.size()).arg(path));
}

// -------------------- 图像加载 --------------------

void AnnotateWidget::on_listImages_currentRowChanged(int row)
{
    if (row < 0 || row >= m_imageFiles.size()) return;
    if (row == m_currentIndex) return; // 同一张，不重载
    saveAnnotationsToTxt();
    loadImage(row);
}

void AnnotateWidget::loadImage(int index)
{
    if (index < 0 || index >= m_imageFiles.size()) return;

    m_currentIndex = index;
    QString path = currentImagePath();
    QPixmap pixmap(path);
    if (pixmap.isNull()) {
        ui->lblStatus->setText("无法加载: " + path);
        return;
    }

    m_viewer->setImage(pixmap);
    m_boxes.clear();
    m_selectedBoxIndex = -1;
    m_undoStack.clear();
    m_redoStack.clear();
    updateUndoButtons();
    loadAnnotationsFromTxt();
    drawBoxes();

    updateFilenameLabel();
    refreshAnnotationTable();
}

QString AnnotateWidget::currentImagePath() const
{
    if (m_currentIndex < 0 || m_currentIndex >= m_imageFiles.size())
        return "";
    return m_imageFiles[m_currentIndex];
}

QString AnnotateWidget::currentTxtPath() const
{
    QString imgPath = currentImagePath();
    if (imgPath.isEmpty()) return "";
    QFileInfo fi(imgPath);
    return fi.absolutePath() + "/" + fi.completeBaseName() + ".txt";
}

void AnnotateWidget::updateFilenameLabel()
{
    ui->lblFilename->setText(QString("[%1/%2] %3")
        .arg(m_currentIndex + 1)
        .arg(m_imageFiles.size())
        .arg(QFileInfo(currentImagePath()).fileName()));
}

// -------------------- 导航 --------------------

void AnnotateWidget::on_btnPrev_clicked()
{
    if (m_currentIndex > 0) {
        saveAnnotationsToTxt();
        int newIdx = m_currentIndex - 1;
        ui->listImages->blockSignals(true);
        ui->listImages->setCurrentRow(newIdx);
        ui->listImages->blockSignals(false);
        loadImage(newIdx);
    }
}

void AnnotateWidget::on_btnNext_clicked()
{
    if (m_currentIndex < m_imageFiles.size() - 1) {
        saveAnnotationsToTxt();
        int newIdx = m_currentIndex + 1;
        ui->listImages->blockSignals(true);
        ui->listImages->setCurrentRow(newIdx);
        ui->listImages->blockSignals(false);
        loadImage(newIdx);
    }
}

void AnnotateWidget::keyPressEvent(QKeyEvent *event)
{
    if (event->modifiers() == Qt::ControlModifier) {
        switch (event->key()) {
        case Qt::Key_Z:  on_btnUndo_clicked(); return;
        case Qt::Key_Y:  on_btnRedo_clicked(); return;
        case Qt::Key_S:  on_btnSave_clicked(); return;
        default: break;
        }
    }

    switch (event->key()) {
    case Qt::Key_A:  on_btnPrev_clicked(); break;
    case Qt::Key_D:  on_btnNext_clicked(); break;
    case Qt::Key_S:  on_btnSave_clicked(); break;
    case Qt::Key_Delete:
        if (m_selectedBoxIndex >= 0 && m_selectedBoxIndex < m_boxes.size()) {
            on_btnDeleteBox_clicked();  // 走按钮逻辑（含 undo 记录）
        }
        break;
    case Qt::Key_W:  on_btnDrawMode_clicked(); break;
    case Qt::Key_E:  on_btnEditMode_clicked(); break;
    case Qt::Key_B:  on_btnBrowseMode_clicked(); break;
    default: QWidget::keyPressEvent(event); break;
    }
}

// -------------------- YOLO 标注读写 --------------------

void AnnotateWidget::loadAnnotationsFromTxt()
{
    QString txtPath = currentTxtPath();
    if (!QFile::exists(txtPath)) return;

    QFile file(txtPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return;

    QPixmap pixmap(currentImagePath());
    double imgW = pixmap.width();
    double imgH = pixmap.height();
    if (imgW <= 0 || imgH <= 0) return;

    QTextStream stream(&file);
    while (!stream.atEnd()) {
        QString line = stream.readLine().trimmed();
        if (line.isEmpty()) continue;
        QStringList parts = line.split(QRegularExpression("\\s+"));
        if (parts.size() < 5) continue;

        int clsId = parts[0].toInt();
        double cx = parts[1].toDouble() * imgW;
        double cy = parts[2].toDouble() * imgH;
        double w  = parts[3].toDouble() * imgW;
        double h  = parts[4].toDouble() * imgH;

        SimpleBox box;
        box.categoryId = clsId;
        box.rect = QRectF(cx - w / 2, cy - h / 2, w, h);
        m_boxes.append(box);
    }
}

void AnnotateWidget::saveAnnotationsToTxt()
{
    QString txtPath = currentTxtPath();
    if (txtPath.isEmpty() || m_boxes.isEmpty()) {
        // 如果没有标注框，删除旧的 .txt 文件（避免残留）
        if (!txtPath.isEmpty() && QFile::exists(txtPath)) {
            // 保留空标注文件（YOLO 训练需要）
        }
        if (txtPath.isEmpty()) return;
    }

    QPixmap pixmap(currentImagePath());
    double imgW = pixmap.width();
    double imgH = pixmap.height();
    if (imgW <= 0 || imgH <= 0) return;

    QFile file(txtPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return;

    QTextStream stream(&file);
    for (const auto &box : m_boxes) {
        double cx = (box.rect.x() + box.rect.width() / 2.0) / imgW;
        double cy = (box.rect.y() + box.rect.height() / 2.0) / imgH;
        double w  = box.rect.width() / imgW;
        double h  = box.rect.height() / imgH;

        cx = qBound(0.0, cx, 1.0);
        cy = qBound(0.0, cy, 1.0);
        w  = qBound(0.0, w, 1.0);
        h  = qBound(0.0, h, 1.0);

        stream << box.categoryId << " "
               << QString::number(cx, 'f', 6) << " "
               << QString::number(cy, 'f', 6) << " "
               << QString::number(w, 'f', 6) << " "
               << QString::number(h, 'f', 6) << "\n";
    }
}

void AnnotateWidget::on_btnSave_clicked()
{
    saveAnnotationsToTxt();
    ui->lblStatus->setText("已保存标注: " + QFileInfo(currentTxtPath()).fileName());
}

// -------------------- 标注框绘制 --------------------

void AnnotateWidget::drawBoxes()
{
    // 阻止 viewer 信号，防止重绘期间 boxSelected/modified 等信号触发野指针访问
    m_viewer->blockSignals(true);

    // 先通过 ImageViewer 安全清空旧标注（同步 scene + 内部列表，防止 double-free）
    m_viewer->clearAnnotationItems();

    // 重新绘制
    for (int i = 0; i < m_boxes.size(); ++i) {
        const auto &box = m_boxes[i];
        int clsId = box.categoryId;
        QRectF rect = box.rect;

        if (!rect.isValid()) continue;

        QList<QColor> palette = {Qt::red, Qt::green, QColor(68, 136, 255),
                                 Qt::yellow, Qt::cyan, Qt::magenta};
        QColor color = palette.value(clsId % palette.size(), Qt::red);

        m_viewer->addAnnotationItem(
            i, clsId,
            m_categories.value(clsId, "?"),
            color, rect);
    }

    m_viewer->blockSignals(false);
}

// -------------------- Viewer 信号处理 --------------------

void AnnotateWidget::onViewerBoxCreated(const QPointF &start, const QPointF &end, int /*categoryId*/)
{
    QRectF r = QRectF(start, end).normalized();
    if (r.width() * r.height() < 100.0) return;

    SimpleBox box;
    box.categoryId = m_currentCategoryId;
    box.rect = r;
    m_boxes.append(box);

    // 记录撤销命令
    UndoCommand cmd;
    cmd.type = UndoCommand::AddBox;
    cmd.boxIndex = m_boxes.size() - 1;
    cmd.newCategoryId = m_currentCategoryId;
    cmd.newRect = r;
    pushUndo(cmd);

    drawBoxes();
    refreshAnnotationTable();
    ui->lblStatus->setText(QString("已添加 %1 个标注框 (Ctrl+Z 撤销)").arg(m_boxes.size()));
}

void AnnotateWidget::onViewerBoxModified(int boxIndex, const QRectF &newRect)
{
    if (boxIndex < 0 || boxIndex >= m_boxes.size()) return;
    if (m_boxes[boxIndex].rect == newRect) return; // 没变化，跳过

    // 记录撤销命令（oldRect 已在 onViewerBoxSelected 中暂存）
    UndoCommand cmd;
    cmd.type = UndoCommand::ModifyBox;
    cmd.boxIndex = boxIndex;
    cmd.oldRect = m_boxes[boxIndex].rect;  // 修改前的 rect
    cmd.newRect = newRect;
    pushUndo(cmd);

    m_boxes[boxIndex].rect = newRect;
    refreshAnnotationTable();
    ui->lblStatus->setText(QString("框 #%1 已调整 (Ctrl+Z 撤销)").arg(boxIndex + 1));
}

void AnnotateWidget::onViewerBoxSelected(int boxIndex)
{
    // 防御：忽略越界的选中信号
    if (boxIndex < -1 || boxIndex >= m_boxes.size()) return;

    m_selectedBoxIndex = boxIndex;
    refreshAnnotationTable();

    if (boxIndex >= 0 && boxIndex < m_boxes.size()) {
        int clsId = m_boxes[boxIndex].categoryId;
        if (clsId >= 0 && clsId < m_categories.size()) {
            ui->comboClass->blockSignals(true);
            ui->comboClass->setCurrentIndex(clsId);
            ui->comboClass->blockSignals(false);
        }
        ui->lblStatus->setText(QString("已选中框 #%1 [%2] — 下拉改类别 / Delete删除")
            .arg(boxIndex + 1).arg(m_categories.value(clsId, "?")));
    } else if (boxIndex == -1) {
        // 取消选中
        ui->lblStatus->setText("已取消选中 — 点击框可重新选择");
    }
}

// -------------------- 标注框操作 --------------------

void AnnotateWidget::on_btnDeleteBox_clicked()
{
    // 优先使用 m_selectedBoxIndex（点击选中时已记录）
    int idx = -1;
    if (m_selectedBoxIndex >= 0 && m_selectedBoxIndex < m_boxes.size()) {
        idx = m_selectedBoxIndex;
    }
    // 回退：尝试从 scene 选中的 item 获取
    if (idx < 0) {
        auto *item = m_viewer->selectedAnnotation();
        if (item) idx = item->boxIndex();
    }
    if (idx < 0 || idx >= m_boxes.size()) {
        QMessageBox::information(this, "提示",
            "请先在图像上点击选中要删除的标注框\n(切换到\"编辑\"模式后点击框)");
        return;
    }
    // 记录撤销命令（在删除前保存数据）
    UndoCommand cmd;
    cmd.type = UndoCommand::DeleteBox;
    cmd.boxIndex = idx;
    cmd.oldCategoryId = m_boxes[idx].categoryId;
    cmd.oldRect = m_boxes[idx].rect;
    pushUndo(cmd);

    m_boxes.removeAt(idx);
    m_selectedBoxIndex = -1;
    drawBoxes();
    refreshAnnotationTable();
    saveAnnotationsToTxt();
    ui->lblStatus->setText(QString("已删除框 #%1，剩余 %2 个 (Ctrl+Z 撤销)").arg(idx + 1).arg(m_boxes.size()));
}

void AnnotateWidget::refreshAnnotationTable()
{
    ui->tableAnnotations->setRowCount(0);
    for (int i = 0; i < m_boxes.size(); ++i) {
        const auto &box = m_boxes[i];
        ui->tableAnnotations->insertRow(i);
        ui->tableAnnotations->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        ui->tableAnnotations->setItem(i, 1, new QTableWidgetItem(
            m_categories.value(box.categoryId, "?")));
        ui->tableAnnotations->setItem(i, 2, new QTableWidgetItem(
            QString("(%1,%2, %3×%4)")
                .arg((int)box.rect.x()).arg((int)box.rect.y())
                .arg((int)box.rect.width()).arg((int)box.rect.height())));
    }
    // 高亮选中框所在行
    if (m_selectedBoxIndex >= 0 && m_selectedBoxIndex < ui->tableAnnotations->rowCount()) {
        ui->tableAnnotations->selectRow(m_selectedBoxIndex);
    }
}

// -------------------- 类别管理 --------------------

void AnnotateWidget::on_btnAddClass_clicked()
{
    QString name = QInputDialog::getText(this, "添加类别", "类别名称:");
    if (name.isEmpty() || m_categories.contains(name)) return;
    m_categories.append(name);
    refreshClassList();
    ui->comboClass->setCurrentIndex(m_categories.size() - 1);
}

void AnnotateWidget::on_btnDeleteClass_clicked()
{
    int idx = ui->comboClass->currentIndex();
    if (idx < 0 || idx >= m_categories.size()) return;
    // 检查是否有标注框使用该类别
    for (const auto &box : m_boxes) {
        if (box.categoryId == idx) {
            QMessageBox::warning(this, "提示",
                QString("类别\"%1\"仍被 %2 个标注框使用，请先删除标注框")
                    .arg(m_categories[idx]).arg(m_boxes.size()));
            return;
        }
    }
    m_categories.removeAt(idx);
    refreshClassList();
}

void AnnotateWidget::on_comboClass_currentIndexChanged(int index)
{
    if (index < 0 || index >= m_categories.size()) return;

    // 如果当前有选中的标注框，更改其类别
    if (m_selectedBoxIndex >= 0 && m_selectedBoxIndex < m_boxes.size()) {
        int oldCls = m_boxes[m_selectedBoxIndex].categoryId;
        if (oldCls == index) return; // 没变化，跳过
        m_boxes[m_selectedBoxIndex].categoryId = index;

        // 记录撤销命令
        UndoCommand cmd;
        cmd.type = UndoCommand::ChangeCategory;
        cmd.boxIndex = m_selectedBoxIndex;
        cmd.oldCategoryId = oldCls;
        cmd.newCategoryId = index;
        pushUndo(cmd);

        drawBoxes();
        refreshAnnotationTable();
        saveAnnotationsToTxt();
        ui->lblStatus->setText(QString("框 #%1 类别已更改: %2 → %3 (Ctrl+Z 撤销)")
            .arg(m_selectedBoxIndex + 1)
            .arg(m_categories.value(oldCls, "?"))
            .arg(m_categories.value(index, "?")));
        return;
    }

    // 无选中框时：更改绘制类别的默认值
    m_currentCategoryId = index;
    QList<QColor> defaultColors = {Qt::red, Qt::green, QColor(68, 136, 255),
                                   Qt::yellow, Qt::cyan, Qt::magenta};
    QColor color = defaultColors.value(index % defaultColors.size(), Qt::red);
    m_viewer->startDrawing(index, color);
}

void AnnotateWidget::refreshClassList()
{
    ui->comboClass->blockSignals(true);
    ui->comboClass->clear();
    QList<QColor> defaultColors = {Qt::red, Qt::green, QColor(68, 136, 255),
                                   Qt::yellow, Qt::cyan, Qt::magenta};
    for (int i = 0; i < m_categories.size(); ++i) {
        QPixmap icon(16, 16);
        icon.fill(defaultColors.value(i % defaultColors.size(), Qt::red));
        ui->comboClass->addItem(QIcon(icon), m_categories[i], i);
    }
    ui->comboClass->blockSignals(false);
    if (ui->comboClass->count() > 0) ui->comboClass->setCurrentIndex(0);
}

// -------------------- 模式切换 --------------------

void AnnotateWidget::on_btnDrawMode_clicked()
{
    m_viewer->setMode(ImageViewer::Draw);
    m_viewer->startDrawing(m_currentCategoryId, Qt::red);
    ui->lblStatus->setText("拖拽鼠标绘制标注框 | A上一张 D下一张 S保存 Delete删除框");
}

void AnnotateWidget::on_btnEditMode_clicked()
{
    m_viewer->setMode(ImageViewer::Edit);
    ui->lblStatus->setText("点击选中标注框后拖拽调整 — Delete删除");
}

void AnnotateWidget::on_btnBrowseMode_clicked()
{
    m_viewer->setMode(ImageViewer::Browse);
    ui->lblStatus->setText("浏览模式 — 滚轮缩放, Ctrl+滚轮缩放");
}

// -------------------- YOLO 导出 --------------------

void AnnotateWidget::on_btnExportYOLO_clicked()
{
    if (m_imageFiles.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先打开图片文件夹");
        return;
    }

    QString exportDir = QFileDialog::getExistingDirectory(this, "选择导出目录");
    if (exportDir.isEmpty()) return;

    // 创建目录结构
    QDir(exportDir).mkpath("images/train");
    QDir(exportDir).mkpath("images/val");
    QDir(exportDir).mkpath("labels/train");
    QDir(exportDir).mkpath("labels/val");

    int n = m_imageFiles.size();
    int trainCount = qMax(1, qRound(n * m_trainRatio));

    for (int i = 0; i < n; ++i) {
        QString imgPath = m_imageFiles[i];
        QFileInfo fi(imgPath);
        QString txtPath = fi.absolutePath() + "/" + fi.completeBaseName() + ".txt";
        QString imgName = fi.fileName();
        QString txtName = fi.completeBaseName() + ".txt";

        QString subset = (i < trainCount) ? "train" : "val";

        QFile::copy(imgPath, exportDir + "/images/" + subset + "/" + imgName);
        if (QFile::exists(txtPath)) {
            QFile::copy(txtPath, exportDir + "/labels/" + subset + "/" + txtName);
        }
    }

    // 创建 data.yaml
    QFile yamlFile(exportDir + "/data.yaml");
    if (yamlFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&yamlFile);
        QString absPath = QDir::fromNativeSeparators(QDir(exportDir).absolutePath());
        out << "path: " << absPath << "\n";
        out << "train: images/train\n";
        out << "val: images/val\n";
        out << "nc: " << m_categories.size() << "\n";
        out << "names: [";
        for (int i = 0; i < m_categories.size(); ++i) {
            if (i > 0) out << ", ";
            out << "'" << m_categories[i] << "'";
        }
        out << "]\n";
    }

    QMessageBox::information(this, "导出完成",
        QString("YOLO数据集已导出到:\n%1\n\n训练集: %2 张\n验证集: %3 张\n类别: %4 个")
            .arg(exportDir).arg(trainCount).arg(n - trainCount).arg(m_categories.size()));
}

// ======================== 撤销 / 重做 ========================

void AnnotateWidget::pushUndo(const UndoCommand &cmd)
{
    m_undoStack.push(cmd);
    m_redoStack.clear();
    if (m_undoStack.size() > MAX_UNDO)
        m_undoStack.removeFirst();
    updateUndoButtons();
}

void AnnotateWidget::updateUndoButtons()
{
    ui->btnUndo->setEnabled(!m_undoStack.isEmpty());
    ui->btnRedo->setEnabled(!m_redoStack.isEmpty());
}

void AnnotateWidget::on_btnUndo_clicked()
{
    if (m_undoStack.isEmpty()) return;

    UndoCommand cmd = m_undoStack.pop();
    executeUndo(cmd);
    m_redoStack.push(cmd);
    updateUndoButtons();

    drawBoxes();
    refreshAnnotationTable();
    saveAnnotationsToTxt();
}

void AnnotateWidget::on_btnRedo_clicked()
{
    if (m_redoStack.isEmpty()) return;

    UndoCommand cmd = m_redoStack.pop();
    executeRedo(cmd);
    m_undoStack.push(cmd);
    updateUndoButtons();

    drawBoxes();
    refreshAnnotationTable();
    saveAnnotationsToTxt();
}

void AnnotateWidget::executeUndo(const UndoCommand &cmd)
{
    switch (cmd.type) {
    case UndoCommand::AddBox:
        // 撤销添加 → 删除该框
        if (cmd.boxIndex >= 0 && cmd.boxIndex < m_boxes.size())
            m_boxes.removeAt(cmd.boxIndex);
        break;
    case UndoCommand::DeleteBox:
        // 撤销删除 → 恢复到原始位置
        {
            SimpleBox box;
            box.categoryId = cmd.oldCategoryId;
            box.rect = cmd.oldRect;
            int idx = qMin(cmd.boxIndex, m_boxes.size());
            m_boxes.insert(idx, box);
        }
        break;
    case UndoCommand::ModifyBox:
        // 撤销修改 → 恢复旧位置
        if (cmd.boxIndex >= 0 && cmd.boxIndex < m_boxes.size())
            m_boxes[cmd.boxIndex].rect = cmd.oldRect;
        break;
    case UndoCommand::ChangeCategory:
        // 撤销改类别 → 恢复旧类别
        if (cmd.boxIndex >= 0 && cmd.boxIndex < m_boxes.size())
            m_boxes[cmd.boxIndex].categoryId = cmd.oldCategoryId;
        break;
    }
}

void AnnotateWidget::executeRedo(const UndoCommand &cmd)
{
    switch (cmd.type) {
    case UndoCommand::AddBox:
        // 重做添加
        {
            SimpleBox box;
            box.categoryId = cmd.newCategoryId;
            box.rect = cmd.newRect.isValid() ? cmd.newRect : cmd.oldRect;
            m_boxes.append(box);
        }
        break;
    case UndoCommand::DeleteBox:
        // 重做删除
        if (cmd.boxIndex >= 0 && cmd.boxIndex < m_boxes.size())
            m_boxes.removeAt(cmd.boxIndex);
        break;
    case UndoCommand::ModifyBox:
        // 重做修改
        if (cmd.boxIndex >= 0 && cmd.boxIndex < m_boxes.size())
            m_boxes[cmd.boxIndex].rect = cmd.newRect;
        break;
    case UndoCommand::ChangeCategory:
        // 重做改类别
        if (cmd.boxIndex >= 0 && cmd.boxIndex < m_boxes.size())
            m_boxes[cmd.boxIndex].categoryId = cmd.newCategoryId;
        break;
    }
}
