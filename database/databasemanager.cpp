#include "database/databasemanager.h"
#include <QDir>
#include <QCoreApplication>
#include <QDebug>

#ifdef HAS_QT_SQL
#include <QSqlError>
#include <QSqlQuery>

#define CHECK_EXEC(q) do { \
    if (!(q).exec()) { \
        m_lastError = (q).lastError().text(); \
        qWarning() << "SQL Error:" << m_lastError; \
        return false; \
    } \
} while(0)

#define HAS_DB (m_connected && m_db.isOpen())
#else
#define HAS_DB (false)
#endif

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager inst;
    return inst;
}

DatabaseManager::DatabaseManager(QObject *parent) : QObject(parent) {}
DatabaseManager::~DatabaseManager() { disconnect(); }

static const char *CONNECTION_NAME = "helmet_main";

bool DatabaseManager::connect(const QString &host, int port,
                               const QString &user, const QString &password,
                               const QString &dbName)
{
#ifdef HAS_QT_SQL
    if (m_db.isOpen()) m_db.close();

    // 先尝试 MySQL
    if (QSqlDatabase::isDriverAvailable("QMYSQL")) {
        m_db = QSqlDatabase::addDatabase("QMYSQL", CONNECTION_NAME);
        m_db.setHostName(host);
        m_db.setPort(port);
        m_db.setUserName(user);
        m_db.setPassword(password);

        if (m_db.open()) {
            QSqlQuery q(m_db);
            q.exec(QString("CREATE DATABASE IF NOT EXISTS `%1` CHARACTER SET utf8mb4").arg(dbName));
            m_db.close();

            m_db.setDatabaseName(dbName);
            if (m_db.open()) {
                m_connected = true;
                m_dbType = "MySQL";
                qDebug() << "MySQL connected:" << host << ":" << port << "/" << dbName;
                return true;
            }
        }
        m_lastError = m_db.lastError().text();
        qWarning() << "MySQL connection failed:" << m_lastError;
        QSqlDatabase::removeDatabase(CONNECTION_NAME);
    } else {
        qWarning() << "QMYSQL driver not available, falling back to SQLite";
    }

    // MySQL 不可用时降级到 SQLite 本地文件
    if (QSqlDatabase::isDriverAvailable("QSQLITE")) {
        QString dbPath = QCoreApplication::applicationDirPath() + "/helmet_data.db";
        m_db = QSqlDatabase::addDatabase("QSQLITE", CONNECTION_NAME);
        m_db.setDatabaseName(dbPath);
        if (m_db.open()) {
            m_connected = true;
            m_dbType = "SQLite";
            qDebug() << "SQLite connected:" << dbPath;
            return true;
        }
        m_lastError = m_db.lastError().text();
        qWarning() << "SQLite connection failed:" << m_lastError;
    }

    m_connected = false;
    return false;
#else
    Q_UNUSED(host); Q_UNUSED(port); Q_UNUSED(user); Q_UNUSED(password); Q_UNUSED(dbName);
    m_lastError = "Qt::Sql module not available. DB disabled.";
    m_connected = false;
    return false;
#endif
}

bool DatabaseManager::isConnected() const { return m_connected; }

void DatabaseManager::disconnect()
{
#ifdef HAS_QT_SQL
    if (m_db.isOpen()) m_db.close();
#endif
    m_connected = false;
}

bool DatabaseManager::initSchema()
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return false;

    // SQLite 需要开启外键约束
    if (m_dbType == "SQLite") {
        QSqlQuery q(m_db);
        q.exec("PRAGMA foreign_keys = ON");
    }

    bool isSQLite = (m_dbType == "SQLite");
    QString autoInc = isSQLite ? "INTEGER PRIMARY KEY AUTOINCREMENT" : "INT AUTO_INCREMENT PRIMARY KEY";
    QString fkRef = isSQLite ? "" : "FOREIGN KEY"; // SQLite 在 CREATE TABLE 中不支持内联 FOREIGN KEY 语法不同
    // 注: SQLite 完全支持 FOREIGN KEY ... REFERENCES ... ON DELETE CASCADE，
    // 只需 PRAGMA foreign_keys = ON

    QStringList stmts;
    stmts << QString("CREATE TABLE IF NOT EXISTS datasets (id %1, name VARCHAR(255) NOT NULL, path VARCHAR(512) NOT NULL, created_at DATETIME DEFAULT CURRENT_TIMESTAMP)").arg(autoInc);

    stmts << QString("CREATE TABLE IF NOT EXISTS images (id %1, dataset_id INT NOT NULL, filename VARCHAR(512) NOT NULL, width INT DEFAULT 0, height INT DEFAULT 0, FOREIGN KEY (dataset_id) REFERENCES datasets(id) ON DELETE CASCADE)").arg(autoInc);

    stmts << QString("CREATE TABLE IF NOT EXISTS categories (id %1, dataset_id INT NOT NULL, name VARCHAR(128) NOT NULL, color VARCHAR(7) DEFAULT '#FF0000', FOREIGN KEY (dataset_id) REFERENCES datasets(id) ON DELETE CASCADE)").arg(autoInc);

    stmts << QString("CREATE TABLE IF NOT EXISTS annotations (id %1, image_id INT NOT NULL, category_id INT NOT NULL, x FLOAT NOT NULL, y FLOAT NOT NULL, w FLOAT NOT NULL, h FLOAT NOT NULL, FOREIGN KEY (image_id) REFERENCES images(id) ON DELETE CASCADE, FOREIGN KEY (category_id) REFERENCES categories(id) ON DELETE CASCADE)").arg(autoInc);

    stmts << QString("CREATE TABLE IF NOT EXISTS train_records (id %1, model_name VARCHAR(255), params_json TEXT, metrics_json TEXT, model_path VARCHAR(512), train_time INT DEFAULT 0, created_at DATETIME DEFAULT CURRENT_TIMESTAMP)").arg(autoInc);

    stmts << QString("CREATE TABLE IF NOT EXISTS infer_records (id %1, image_path VARCHAR(512), model_path VARCHAR(512), mode VARCHAR(32), result_json TEXT, inference_time_ms INT DEFAULT 0, created_at DATETIME DEFAULT CURRENT_TIMESTAMP)").arg(autoInc);

    QSqlQuery q(m_db);
    for (const auto &sql : stmts) {
        if (!q.exec(sql)) {
            m_lastError = q.lastError().text();
            qWarning() << "Schema error:" << m_lastError;
            return false;
        }
    }
    return true;
#else
    return false;
#endif
}

QString DatabaseManager::lastError() const { return m_lastError; }

// ---- 数据集 ----
int DatabaseManager::createDataset(const QString &name, const QString &path)
{
    QDir().mkpath(path);
#ifdef HAS_QT_SQL
    if (!HAS_DB) return 1; // fallback: return fake ID
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO datasets (name, path) VALUES (?, ?)");
    q.addBindValue(name); q.addBindValue(path);
    if (!q.exec()) { m_lastError = q.lastError().text(); return -1; }
    return q.lastInsertId().toInt();
#else
    Q_UNUSED(name);
    return 1; // stub
#endif
}

bool DatabaseManager::deleteDataset(int datasetId)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return true;
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM datasets WHERE id = ?");
    q.addBindValue(datasetId);
    CHECK_EXEC(q);
    return true;
#else
    Q_UNUSED(datasetId); return true;
#endif
}

QList<DatasetInfo> DatabaseManager::loadDatasets()
{
#ifdef HAS_QT_SQL
    QList<DatasetInfo> list;
    if (!HAS_DB) return list;
    QSqlQuery q(m_db);
    q.exec("SELECT id, name, path, created_at FROM datasets ORDER BY id DESC");
    while (q.next()) {
        DatasetInfo d; d.id = q.value(0).toInt(); d.name = q.value(1).toString();
        d.path = q.value(2).toString(); d.createdAt = q.value(3).toDateTime();
        list.append(d);
    }
    return list;
#else
    return {};
#endif
}

// ---- 图像 ----
int DatabaseManager::addImage(int datasetId, const QString &filename, int w, int h)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return 1;
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO images (dataset_id, filename, width, height) VALUES (?, ?, ?, ?)");
    q.addBindValue(datasetId); q.addBindValue(filename); q.addBindValue(w); q.addBindValue(h);
    if (!q.exec()) { m_lastError = q.lastError().text(); return -1; }
    return q.lastInsertId().toInt();
#else
    Q_UNUSED(datasetId); Q_UNUSED(filename); Q_UNUSED(w); Q_UNUSED(h); return 1;
#endif
}

bool DatabaseManager::deleteImage(int imageId)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return true;
    QSqlQuery q(m_db); q.prepare("DELETE FROM images WHERE id = ?"); q.addBindValue(imageId);
    CHECK_EXEC(q); return true;
#else
    Q_UNUSED(imageId); return true;
#endif
}

QList<ImageInfo> DatabaseManager::loadImages(int datasetId)
{
#ifdef HAS_QT_SQL
    QList<ImageInfo> list;
    if (!HAS_DB) return list;
    QSqlQuery q(m_db);
    q.prepare("SELECT id, dataset_id, filename, width, height FROM images WHERE dataset_id = ?");
    q.addBindValue(datasetId); q.exec();
    while (q.next()) {
        ImageInfo info; info.id = q.value(0).toInt(); info.datasetId = q.value(1).toInt();
        info.filename = q.value(2).toString(); info.width = q.value(3).toInt(); info.height = q.value(4).toInt();
        list.append(info);
    }
    return list;
#else
    Q_UNUSED(datasetId); return {};
#endif
}

bool DatabaseManager::updateImageSize(int imageId, int w, int h)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return true;
    QSqlQuery q(m_db);
    q.prepare("UPDATE images SET width=?, height=? WHERE id=?");
    q.addBindValue(w); q.addBindValue(h); q.addBindValue(imageId);
    CHECK_EXEC(q); return true;
#else
    Q_UNUSED(imageId); Q_UNUSED(w); Q_UNUSED(h); return true;
#endif
}

// ---- 类别 ----
int DatabaseManager::addCategory(int datasetId, const QString &name, const QString &color)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return 1;
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO categories (dataset_id, name, color) VALUES (?, ?, ?)");
    q.addBindValue(datasetId); q.addBindValue(name); q.addBindValue(color);
    if (!q.exec()) { m_lastError = q.lastError().text(); return -1; }
    return q.lastInsertId().toInt();
#else
    Q_UNUSED(datasetId); Q_UNUSED(name); Q_UNUSED(color); return 1;
#endif
}

bool DatabaseManager::deleteCategory(int categoryId)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return true;
    QSqlQuery q(m_db); q.prepare("DELETE FROM categories WHERE id = ?"); q.addBindValue(categoryId);
    CHECK_EXEC(q); return true;
#else
    Q_UNUSED(categoryId); return true;
#endif
}

QList<CategoryInfo> DatabaseManager::loadCategories(int datasetId)
{
#ifdef HAS_QT_SQL
    QList<CategoryInfo> list;
    if (!HAS_DB) return list;
    QSqlQuery q(m_db);
    q.prepare("SELECT id, name, color FROM categories WHERE dataset_id = ? ORDER BY id");
    q.addBindValue(datasetId); q.exec();
    while (q.next()) {
        CategoryInfo c; c.id = q.value(0).toInt(); c.name = q.value(1).toString(); c.color = q.value(2).toString();
        list.append(c);
    }
    return list;
#else
    Q_UNUSED(datasetId); return {};
#endif
}

bool DatabaseManager::updateCategory(int id, const QString &name, const QString &color)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return true;
    QSqlQuery q(m_db);
    q.prepare("UPDATE categories SET name=?, color=? WHERE id=?"); q.addBindValue(name); q.addBindValue(color); q.addBindValue(id);
    CHECK_EXEC(q); return true;
#else
    Q_UNUSED(id); Q_UNUSED(name); Q_UNUSED(color); return true;
#endif
}

// ---- 标注 ----
int DatabaseManager::addAnnotation(int imageId, int categoryId, float x, float y, float w, float h)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return 1;
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO annotations (image_id, category_id, x, y, w, h) VALUES (?, ?, ?, ?, ?, ?)");
    q.addBindValue(imageId); q.addBindValue(categoryId); q.addBindValue(x); q.addBindValue(y); q.addBindValue(w); q.addBindValue(h);
    if (!q.exec()) { m_lastError = q.lastError().text(); return -1; }
    return q.lastInsertId().toInt();
#else
    Q_UNUSED(imageId); Q_UNUSED(categoryId); Q_UNUSED(x); Q_UNUSED(y); Q_UNUSED(w); Q_UNUSED(h); return 1;
#endif
}

bool DatabaseManager::deleteAnnotation(int annotationId)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return true;
    QSqlQuery q(m_db); q.prepare("DELETE FROM annotations WHERE id = ?"); q.addBindValue(annotationId);
    CHECK_EXEC(q); return true;
#else
    Q_UNUSED(annotationId); return true;
#endif
}

bool DatabaseManager::deleteAnnotationsByImage(int imageId)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return true;
    QSqlQuery q(m_db); q.prepare("DELETE FROM annotations WHERE image_id = ?"); q.addBindValue(imageId);
    CHECK_EXEC(q); return true;
#else
    Q_UNUSED(imageId); return true;
#endif
}

bool DatabaseManager::updateAnnotation(int id, int categoryId, float x, float y, float w, float h)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return true;
    QSqlQuery q(m_db);
    q.prepare("UPDATE annotations SET category_id=?, x=?, y=?, w=?, h=? WHERE id=?");
    q.addBindValue(categoryId); q.addBindValue(x); q.addBindValue(y); q.addBindValue(w); q.addBindValue(h); q.addBindValue(id);
    CHECK_EXEC(q); return true;
#else
    Q_UNUSED(id); Q_UNUSED(categoryId); Q_UNUSED(x); Q_UNUSED(y); Q_UNUSED(w); Q_UNUSED(h); return true;
#endif
}

QList<AnnotationInfo> DatabaseManager::loadAnnotations(int imageId)
{
#ifdef HAS_QT_SQL
    QList<AnnotationInfo> list;
    if (!HAS_DB) return list;
    QSqlQuery q(m_db);
    q.prepare("SELECT id, image_id, category_id, x, y, w, h FROM annotations WHERE image_id = ?");
    q.addBindValue(imageId); q.exec();
    while (q.next()) {
        AnnotationInfo a; a.id = q.value(0).toInt(); a.imageId = q.value(1).toInt(); a.categoryId = q.value(2).toInt();
        a.x = q.value(3).toFloat(); a.y = q.value(4).toFloat(); a.w = q.value(5).toFloat(); a.h = q.value(6).toFloat();
        list.append(a);
    }
    return list;
#else
    Q_UNUSED(imageId); return {};
#endif
}

// ---- 训练记录 ----
int DatabaseManager::saveTrainRecord(const TrainRecordInfo &record)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return 1;
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO train_records (model_name, params_json, metrics_json, model_path, train_time) VALUES (?, ?, ?, ?, ?)");
    q.addBindValue(record.modelName); q.addBindValue(record.paramsJson); q.addBindValue(record.metricsJson);
    q.addBindValue(record.modelPath); q.addBindValue(record.trainTimeSec);
    if (!q.exec()) { m_lastError = q.lastError().text(); return -1; }
    return q.lastInsertId().toInt();
#else
    Q_UNUSED(record); return 1;
#endif
}

QList<TrainRecordInfo> DatabaseManager::loadTrainRecords()
{
#ifdef HAS_QT_SQL
    QList<TrainRecordInfo> list;
    if (!HAS_DB) return list;
    QSqlQuery q(m_db);
    q.exec("SELECT id, model_name, params_json, metrics_json, model_path, train_time, created_at FROM train_records ORDER BY id DESC");
    while (q.next()) {
        TrainRecordInfo r; r.id = q.value(0).toInt(); r.modelName = q.value(1).toString();
        r.paramsJson = q.value(2).toString(); r.metricsJson = q.value(3).toString();
        r.modelPath = q.value(4).toString(); r.trainTimeSec = q.value(5).toInt(); r.createdAt = q.value(6).toDateTime();
        list.append(r);
    }
    return list;
#else
    return {};
#endif
}

// ---- 推理记录 ----
int DatabaseManager::saveInferRecord(const InferRecordInfo &record)
{
#ifdef HAS_QT_SQL
    if (!HAS_DB) return 1;
    QSqlQuery q(m_db);
    q.prepare("INSERT INTO infer_records (image_path, model_path, mode, result_json, inference_time_ms) VALUES (?, ?, ?, ?, ?)");
    q.addBindValue(record.imagePath); q.addBindValue(record.modelPath); q.addBindValue(record.mode);
    q.addBindValue(record.resultJson); q.addBindValue(record.inferenceTimeMs);
    if (!q.exec()) { m_lastError = q.lastError().text(); return -1; }
    return q.lastInsertId().toInt();
#else
    Q_UNUSED(record); return 1;
#endif
}

QList<InferRecordInfo> DatabaseManager::loadInferRecords()
{
#ifdef HAS_QT_SQL
    QList<InferRecordInfo> list;
    if (!HAS_DB) return list;
    QSqlQuery q(m_db);
    q.exec("SELECT id, image_path, model_path, mode, result_json, inference_time_ms, created_at FROM infer_records ORDER BY id DESC");
    while (q.next()) {
        InferRecordInfo r; r.id = q.value(0).toInt(); r.imagePath = q.value(1).toString();
        r.modelPath = q.value(2).toString(); r.mode = q.value(3).toString();
        r.resultJson = q.value(4).toString(); r.inferenceTimeMs = q.value(5).toInt(); r.createdAt = q.value(6).toDateTime();
        list.append(r);
    }
    return list;
#else
    return {};
#endif
}
