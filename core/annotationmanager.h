#ifndef ANNOTATIONMANAGER_H
#define ANNOTATIONMANAGER_H
#include <QObject>
#include <QStack>
#include <QRectF>
#include "database/databasemanager.h"

struct AnnotationCommand {
    enum Type { AddBox, DeleteBox, ModifyBox, ChangeCategory };
    Type type;
    int imageId;
    int boxDbId;
    int boxIndex;
    int oldCategoryId;
    int newCategoryId;
    QRectF oldRect;
    QRectF newRect;
};

class AnnotationManager : public QObject
{
    Q_OBJECT
public:
    explicit AnnotationManager(QObject *parent = nullptr);
    int  createDataset(const QString &name, const QString &path);
    bool deleteDataset(int datasetId);
    QList<DatasetInfo> datasets() const;
    void setCurrentDataset(int datasetId);
    bool importImages(const QStringList &filePaths);
    QList<ImageInfo> imageList() const;
    bool setCurrentImageIndex(int index);
    int  currentImageIndex() const;
    ImageInfo currentImageInfo() const;
    int  addCategory(const QString &name, const QString &color);
    bool deleteCategory(int categoryId);
    QList<CategoryInfo> categories() const;
    void setCurrentCategory(int index);
    int  currentCategoryId() const;
    void addBox(const QRectF &pixelRect, int categoryId);
    void deleteBox(int boxIndex);
    void modifyBox(int boxIndex, const QRectF &pixelRect);
    void changeBoxCategory(int boxIndex, int newCategoryId);
    QList<AnnotationInfo> annotations() const;
    bool canUndo() const;
    bool canRedo() const;
    void undo();
    void redo();
    bool exportYOLOFormat(const QString &exportDir, double trainRatio);
    bool saveAnnotationsToDb(int imageId);

signals:
    void datasetChanged();
    void imageChanged(const ImageInfo &info);
    void annotationsChanged();
    void categoriesChanged();
    void undoStateChanged(bool canUndo, bool canRedo);
    void statusMessage(const QString &msg);

private:
    int m_currentDatasetId = -1;
    int m_currentImageIndex = -1;
    int m_currentCategoryIndex = 0;
    QList<ImageInfo> m_images;
    QList<AnnotationInfo> m_annotations;
    QStack<AnnotationCommand> m_undoStack;
    QStack<AnnotationCommand> m_redoStack;
    static const int MAX_UNDO = 50;
    void pushUndo(const AnnotationCommand &cmd);
    void syncYoloTxt(const QString &imagePath, const QList<AnnotationInfo> &anns);
    AnnotationInfo toAnnotationInfo(const QRectF &pixelRect, int categoryId) const;
};
#endif
