#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QDateTime>
#include <QColor>
#include <QVariant>
#include <QList>
#include <QRectF>

#ifdef HAS_QT_SQL
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#endif

// ---- 数据结构 ----

struct CategoryInfo {
    int id = 0;
    QString name;
    QString color = "#FF0000";
};

struct DatasetInfo {
    int id = 0;
    QString name;
    QString path;
    QDateTime createdAt;
};

struct ImageInfo {
    int id = 0;
    int datasetId = 0;
    QString filename;
    int width = 0;
    int height = 0;
};

struct AnnotationInfo {
    int id = 0;
    int imageId = 0;
    int categoryId = 0;
    float x = 0, y = 0, w = 0, h = 0;
    QRectF pixelRect(float imgW, float imgH) const {
        float px = x * imgW, py = y * imgH, pw = w * imgW, ph = h * imgH;
        return QRectF(px - pw/2, py - ph/2, pw, ph);
    }
};

struct TrainRecordInfo {
    int id = 0;
    QString modelName;
    QString paramsJson;
    QString metricsJson;
    QString modelPath;
    int trainTimeSec = 0;
    QDateTime createdAt;
};

struct InferRecordInfo {
    int id = 0;
    QString imagePath;
    QString modelPath;
    QString mode;
    QString resultJson;
    int inferenceTimeMs = 0;
    QDateTime createdAt;
};

// ---- DatabaseManager ----

class DatabaseManager : public QObject
{
    Q_OBJECT

public:
    static DatabaseManager& instance();

    bool connect(const QString &host = "127.0.0.1", int port = 3306,
                 const QString &user = "root", const QString &password = "zhongzhi",
                 const QString &dbName = "helmet_annotation");
    bool isConnected() const;
    void disconnect();
    bool initSchema();

    int  createDataset(const QString &name, const QString &path);
    bool deleteDataset(int datasetId);
    QList<DatasetInfo> loadDatasets();

    int  addImage(int datasetId, const QString &filename, int w, int h);
    bool deleteImage(int imageId);
    QList<ImageInfo> loadImages(int datasetId);
    bool updateImageSize(int imageId, int w, int h);

    int  addCategory(int datasetId, const QString &name, const QString &color);
    bool deleteCategory(int categoryId);
    QList<CategoryInfo> loadCategories(int datasetId);
    bool updateCategory(int id, const QString &name, const QString &color);

    int  addAnnotation(int imageId, int categoryId, float x, float y, float w, float h);
    bool deleteAnnotation(int annotationId);
    bool deleteAnnotationsByImage(int imageId);
    bool updateAnnotation(int id, int categoryId, float x, float y, float w, float h);
    QList<AnnotationInfo> loadAnnotations(int imageId);

    int  saveTrainRecord(const TrainRecordInfo &record);
    QList<TrainRecordInfo> loadTrainRecords();

    int  saveInferRecord(const InferRecordInfo &record);
    QList<InferRecordInfo> loadInferRecords();

    QString lastError() const;

private:
    DatabaseManager(QObject *parent = nullptr);
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

#ifdef HAS_QT_SQL
    QSqlDatabase m_db;
#endif
    QString m_lastError;
    QString m_dbType;
    bool m_connected = false;
};

#endif // DATABASEMANAGER_H
