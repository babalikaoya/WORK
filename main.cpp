#include <QApplication>
#include <QMessageBox>
#include "mainwindow.h"
#include "database/databasemanager.h"

int main(int argc, char *argv[])
{

    QApplication a(argc, argv);

    // 初始化数据库（优先 MySQL，不可用时自动降级到 SQLite）
    auto &db = DatabaseManager::instance();
    if (!db.connect("127.0.0.1", 3306, "root", "zhongzhi", "helmet_annotation")) {
        qWarning() << "Database connection failed:" << db.lastError();
    } else {
        db.initSchema();
        qDebug() << "Database initialized (" << (db.isConnected() ? "connected" : "failed") << ")";
    }

    MainWindow w;
    w.show();
    return a.exec();
}
