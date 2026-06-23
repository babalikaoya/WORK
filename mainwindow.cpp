#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "detectwidget.h"
#include "annotatewidget.h"
#include "trainwidget.h"
#include "database/databasemanager.h"
#include "widgets/imageviewer.h"
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QAction>
#include <QMessageBox>
#include <QApplication>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("安全帽检测标注系统 v1.0");
    resize(1400, 850);

    setupMenuBar();
    setupToolBar();
    setupStatusBar();

    // 创建三个页面
    m_detectWidget = new DetectWidget(this);
    m_annotateWidget = new AnnotateWidget(this);
    m_trainWidget = new TrainWidget(this);

    ui->stackedWidget->addWidget(m_detectWidget);   // 0
    ui->stackedWidget->addWidget(m_annotateWidget);  // 1
    ui->stackedWidget->addWidget(m_trainWidget);     // 2

    connect(ui->stackedWidget, &QStackedWidget::currentChanged, this, &MainWindow::onPageChanged);

    // 状态栏坐标同步 - 标注页
    if (auto *v = m_annotateWidget->imageViewer()) {
        connect(v, &ImageViewer::mousePositionChanged, this, [=](const QPointF &pos) {
            m_statusPosLabel->setText(QString("坐标: (%1, %2)").arg((int)pos.x()).arg((int)pos.y()));
            m_statusZoomLabel->setText(QString("缩放: %1%").arg((int)(v->currentZoom() * 100)));
        });
    }

    // 默认显示标注页
    on_btnAnnotate_clicked();
}

MainWindow::~MainWindow() { delete ui; }

// -------------------- 菜单栏 --------------------
void MainWindow::setupMenuBar()
{
    QMenuBar *mb = menuBar();

    // 文件菜单
    QMenu *fileMenu = mb->addMenu("文件(&F)");
    QAction *actNewDS = fileMenu->addAction("新建数据集...");
    QAction *actImport = fileMenu->addAction("导入图像...");
    QAction *actExport = fileMenu->addAction("导出YOLO数据集...");
    fileMenu->addSeparator();
    QAction *actExit = fileMenu->addAction("退出(&X)");
    connect(actExit, &QAction::triggered, qApp, &QApplication::quit);
    Q_UNUSED(actNewDS); Q_UNUSED(actImport); Q_UNUSED(actExport);

    // 编辑菜单
    QMenu *editMenu = mb->addMenu("编辑(&E)");
    QAction *actUndo = editMenu->addAction("撤销(&Z)");
    actUndo->setShortcut(QKeySequence("Ctrl+Z"));
    QAction *actRedo = editMenu->addAction("重做(&Y)");
    actRedo->setShortcut(QKeySequence("Ctrl+Y"));
    editMenu->addSeparator();
    QAction *actDel = editMenu->addAction("删除选中框");
    actDel->setShortcut(QKeySequence(Qt::Key_Delete));

    // 视图菜单
    QMenu *viewMenu = mb->addMenu("视图(&V)");
    QAction *actZoomIn = viewMenu->addAction("放大(&+)");
    actZoomIn->setShortcut(QKeySequence("Ctrl+="));
    QAction *actZoomOut = viewMenu->addAction("缩小(&-)");
    actZoomOut->setShortcut(QKeySequence("Ctrl+-"));
    QAction *actFit = viewMenu->addAction("适合窗口");
    actFit->setShortcut(QKeySequence("Ctrl+0"));
    QAction *actRotate = viewMenu->addAction("旋转90°");
    actRotate->setShortcut(QKeySequence("Ctrl+R"));

    // 连接视图快捷键到当前活动的 viewer
    connect(actZoomIn, &QAction::triggered, this, [=]() {
        if (auto *v = m_annotateWidget->imageViewer()) v->zoomIn();
    });
    connect(actZoomOut, &QAction::triggered, this, [=]() {
        if (auto *v = m_annotateWidget->imageViewer()) v->zoomOut();
    });
    connect(actFit, &QAction::triggered, this, [=]() {
        if (auto *v = m_annotateWidget->imageViewer()) v->zoomToFit();
    });
    connect(actRotate, &QAction::triggered, this, [=]() {
        if (auto *v = m_annotateWidget->imageViewer()) v->rotate90();
    });

    // 工具菜单
    QMenu *toolMenu = mb->addMenu("工具(&T)");
    toolMenu->addAction("模型量化...");

    // 帮助菜单
    QMenu *helpMenu = mb->addMenu("帮助(&H)");
    QAction *actAbout = helpMenu->addAction("关于...");
    connect(actAbout, &QAction::triggered, this, [=]() {
        QMessageBox::about(this, "关于", "安全帽检测标注系统 v1.0\n\n基于 Qt 6 + YOLOv8 + MySQL\n"
                                          "功能: 数据标注 / 模型训练 / 模型量化 / 图像推理");
    });
}

// -------------------- 工具栏 --------------------
void MainWindow::setupToolBar()
{
    QToolBar *tb = addToolBar("主工具栏");
    tb->setMovable(false);
    tb->setIconSize(QSize(20, 20));

    QAction *actZoomIn = tb->addAction("放大");
    QAction *actZoomOut = tb->addAction("缩小");
    QAction *actFit = tb->addAction("适应");
    QAction *actRotate = tb->addAction("旋转");

    connect(actZoomIn, &QAction::triggered, this, [=]() {
        if (auto *v = m_annotateWidget->imageViewer()) v->zoomIn();
    });
    connect(actZoomOut, &QAction::triggered, this, [=]() {
        if (auto *v = m_annotateWidget->imageViewer()) v->zoomOut();
    });
    connect(actFit, &QAction::triggered, this, [=]() {
        if (auto *v = m_annotateWidget->imageViewer()) v->zoomToFit();
    });
    connect(actRotate, &QAction::triggered, this, [=]() {
        if (auto *v = m_annotateWidget->imageViewer()) v->rotate90();
    });
}

// -------------------- 状态栏 --------------------
void MainWindow::setupStatusBar()
{
    QStatusBar *sb = statusBar();
    m_statusDbLabel = new QLabel("MySQL: 检测中...", this);
    m_statusPosLabel = new QLabel("坐标: (0, 0)", this);
    m_statusZoomLabel = new QLabel("缩放: 100%", this);

    sb->addWidget(m_statusDbLabel);
    sb->addPermanentWidget(m_statusPosLabel);
    sb->addPermanentWidget(m_statusZoomLabel);

    updateStatusDb(DatabaseManager::instance().isConnected());
}

void MainWindow::updateStatusDb(bool connected)
{
    if (connected)
        m_statusDbLabel->setText("MySQL: 已连接 ✓");
    else
        m_statusDbLabel->setText("MySQL: 未连接 ✗");
}

// -------------------- 页面切换 --------------------
void MainWindow::onPageChanged(int index)
{
    setNavButtonStyle(index);
}

void MainWindow::on_btnAnnotate_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
    setNavButtonStyle(1);
}

void MainWindow::on_btnTrain_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
    setNavButtonStyle(2);
}

void MainWindow::on_btnDetect_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
    setNavButtonStyle(0);
}

void MainWindow::setNavButtonStyle(int index)
{
    QString normal = "QPushButton { padding: 14px; font-size: 15px; background-color: #f0f0f0; border: 1px solid #ccc; }";
    QString active = "QPushButton { padding: 14px; font-size: 15px; background-color: #4CAF50; color: white; font-weight: bold; border: 1px solid #4CAF50; }";

    ui->btnDetect->setStyleSheet(index == 0 ? active : normal);
    ui->btnAnnotate->setStyleSheet(index == 1 ? active : normal);
    ui->btnTrain->setStyleSheet(index == 2 ? active : normal);
}
