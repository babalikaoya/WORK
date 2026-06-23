#include "detectwidget.h"
#include "ui_detectwidget.h"
#include "widgets/imageviewer.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

DetectWidget::DetectWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DetectWidget)
    , m_manager(new InferenceManager(this))
{
    ui->setupUi(this);

    // 创建 ImageViewer 替换 QLabel
    m_viewer = new ImageViewer(this);
    m_viewer->setMode(ImageViewer::Browse);
    auto *parentLayout = ui->lblImage->parentWidget() ? ui->lblImage->parentWidget()->layout() : nullptr;
    if (parentLayout) {
        parentLayout->replaceWidget(ui->lblImage, m_viewer);
        ui->lblImage->deleteLater();
    }

    // 默认模型路径
    ui->txtPythonModel->setText("D:/PythonProject/data/runs/detect/train/weights/best.pt");
    ui->txtCppModel->setText("D:/PythonProject/data/runs/detect/train/weights/best.onnx");

    // 置信度
    ui->sliderConf->setRange(1, 99);
    ui->sliderConf->setValue(25);
    ui->lblConfValue->setText("0.25");
    connect(ui->sliderConf, &QSlider::valueChanged, this, [=](int v) {
        ui->lblConfValue->setText(QString::number(v / 100.0, 'f', 2));
    });

    // IoU
    ui->sliderIoU->setRange(1, 99);
    ui->sliderIoU->setValue(45);
    ui->lblIoUValue->setText("0.45");
    connect(ui->sliderIoU, &QSlider::valueChanged, this, [=](int v) {
        ui->lblIoUValue->setText(QString::number(v / 100.0, 'f', 2));
    });

    // InferenceManager 信号
    connect(m_manager, &InferenceManager::inferenceResult, this, &DetectWidget::onInferenceResult);
    connect(m_manager, &InferenceManager::inferenceLog, this, &DetectWidget::onInferenceLog);
    connect(m_manager, &InferenceManager::inferenceError, this, &DetectWidget::onInferenceError);

    ui->lblStatus->setText("就绪 — 选择图像和模型后开始推理");
}

DetectWidget::~DetectWidget()
{
    // 先停止推理进程，防止野回调
    if (m_manager) m_manager->stopAll();
    delete ui;
}
ImageViewer* DetectWidget::imageViewer() const { return m_viewer; }

// -------------------- 文件选择 --------------------
void DetectWidget::on_btnSelectImage_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "选择图像", "",
        "Images (*.jpg *.jpeg *.png *.bmp)");
    if (!path.isEmpty()) {
        ui->txtImagePath->setText(path);
        QPixmap pixmap(path);
        if (!pixmap.isNull()) m_viewer->setImage(pixmap);
    }
}

void DetectWidget::on_btnSelectPythonModel_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "选择Python模型", "", "PyTorch (*.pt *.pth)");
    if (!path.isEmpty()) ui->txtPythonModel->setText(path);
}

void DetectWidget::on_btnSelectCppModel_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "选择ONNX模型", "", "ONNX (*.onnx)");
    if (!path.isEmpty()) ui->txtCppModel->setText(path);
}

// -------------------- 推理 --------------------
void DetectWidget::on_btnPythonInfer_clicked()
{
    if (ui->txtImagePath->text().isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择图像");
        return;
    }
    ui->btnPythonInfer->setEnabled(false);
    ui->lblStatus->setText("Python 推理中...");

    InferConfig config;
    config.imagePath = ui->txtImagePath->text();
    config.pythonModelPath = ui->txtPythonModel->text();
    config.confidence = ui->sliderConf->value() / 100.0;
    config.iouThreshold = ui->sliderIoU->value() / 100.0;
    m_manager->runPythonInference(config);
}

void DetectWidget::on_btnCppInfer_clicked()
{
    if (ui->txtImagePath->text().isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择图像");
        return;
    }
    if (ui->txtCppModel->text().isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择C++模型文件(.onnx)");
        return;
    }
    ui->btnCppInfer->setEnabled(false);
    ui->lblStatus->setText("C++ 推理中...");

    InferConfig config;
    config.imagePath = ui->txtImagePath->text();
    config.cppModelPath = ui->txtCppModel->text();
    config.confidence = ui->sliderConf->value() / 100.0;
    config.iouThreshold = ui->sliderIoU->value() / 100.0;
    m_manager->runCppInference(config);
}

// -------------------- 结果展示 --------------------
void DetectWidget::onInferenceResult(const InferResult &result)
{
    ui->btnPythonInfer->setEnabled(true);
    ui->btnCppInfer->setEnabled(true);

    if (result.mode == "Python") {
        m_lastPythonResult = result;
        showResultOnViewer(result, QColor(255, 80, 80)); // 红色
        ui->lblPythonTime->setText(QString("Python: %1 ms").arg(result.inferenceTimeMs));
    } else {
        m_lastCppResult = result;
        showResultOnViewer(result, QColor(80, 80, 255)); // 蓝色
        ui->lblCppTime->setText(QString("C++: %1 ms").arg(result.inferenceTimeMs));
    }

    updateResultTable(result);
    ui->lblStatus->setText(QString("[%1] 检测到 %2 个目标, 耗时 %3 ms")
        .arg(result.mode).arg(result.detections.size()).arg(result.inferenceTimeMs));

    // 如果两个结果都有，绘制对比
    if (!m_lastPythonResult.detections.isEmpty() || !m_lastCppResult.detections.isEmpty())
        drawComparison();
}

void DetectWidget::onInferenceLog(const QString &line) { ui->txtLog->append(line); }

void DetectWidget::onInferenceError(const QString &error)
{
    ui->btnPythonInfer->setEnabled(true);
    ui->btnCppInfer->setEnabled(true);
    ui->lblStatus->setText("推理错误: " + error.left(100));
    ui->txtLog->append("错误: " + error);
}

void DetectWidget::showResultOnViewer(const InferResult &result, const QColor &color)
{
    if (result.detections.isEmpty()) return;

    // 仅在首次或图像变更时加载原始图（避免反复reload导致闪烁和item丢失）
    QString imgPath = ui->txtImagePath->text();
    if (imgPath.isEmpty()) return;

    QPixmap pixmap(imgPath);
    if (pixmap.isNull()) {
        ui->lblStatus->setText("无法加载图像: " + imgPath);
        return;
    }

    // setImage 会清空所有标注，所以只调用一次
    m_viewer->setImage(pixmap);

    // 绘制检测框（classId + text label + color）
    for (int i = 0; i < result.detections.size(); ++i) {
        const auto &det = result.detections[i];
        QRectF bbox = det.bbox;
        if (!bbox.isValid() || bbox.isEmpty()) continue;

        double conf = qBound(0.0, det.confidence, 1.0);
        QString label = QString("%1 %2%").arg(det.className).arg((int)(conf * 100));
        m_viewer->addAnnotationItem(i, 0, label, color, bbox);
    }
}

void DetectWidget::updateResultTable(const InferResult &result)
{
    ui->tableResults->setRowCount(0);
    for (int i = 0; i < result.detections.size(); ++i) {
        const auto &det = result.detections[i];
        if (det.className.isEmpty()) continue;
        int row = ui->tableResults->rowCount();
        ui->tableResults->insertRow(row);
        ui->tableResults->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
        ui->tableResults->setItem(row, 1, new QTableWidgetItem(det.className));
        ui->tableResults->setItem(row, 2, new QTableWidgetItem(
            QString::number(det.confidence * 100, 'f', 1) + "%"));
        ui->tableResults->setItem(row, 3, new QTableWidgetItem(
            QString("(%1,%2, %3×%4)")
                .arg((int)det.bbox.x()).arg((int)det.bbox.y())
                .arg((int)det.bbox.width()).arg((int)det.bbox.height())));
        ui->tableResults->setItem(row, 4, new QTableWidgetItem(result.mode));
    }
}

void DetectWidget::drawComparison()
{
    // 在图像上叠加两种推理结果（Python红色 / C++蓝色）
    if (m_lastPythonResult.detections.isEmpty() && m_lastCppResult.detections.isEmpty())
        return;

    // 确保背景图像已加载
    QPixmap pixmap(ui->txtImagePath->text());
    if (pixmap.isNull()) return;
    m_viewer->setImage(pixmap);

    int idx = 0;
    // Python 结果 — 红色
    for (int i = 0; i < m_lastPythonResult.detections.size(); ++i) {
        const auto &det = m_lastPythonResult.detections[i];
        if (!det.bbox.isValid()) continue;
        QString label = QString("%1 %2% [Py]").arg(det.className).arg((int)(det.confidence * 100));
        m_viewer->addAnnotationItem(idx++, 0, label, QColor(255, 80, 80), det.bbox);
    }
    // C++ 结果 — 蓝色
    for (int i = 0; i < m_lastCppResult.detections.size(); ++i) {
        const auto &det = m_lastCppResult.detections[i];
        if (!det.bbox.isValid()) continue;
        QString label = QString("%1 %2% [C++]").arg(det.className).arg((int)(det.confidence * 100));
        m_viewer->addAnnotationItem(idx++, 0, label, QColor(80, 80, 255), det.bbox);
    }
    ui->lblStatus->setText(QString("对比模式: Python %1个, C++ %2个")
        .arg(m_lastPythonResult.detections.size()).arg(m_lastCppResult.detections.size()));
}

// -------------------- 保存 --------------------
void DetectWidget::on_btnSaveResult_clicked()
{
    QPixmap pixmap = m_viewer->grab();
    if (!pixmap.isNull()) {
        QString path = QFileDialog::getSaveFileName(this, "保存结果", "", "图片 (*.jpg)");
        if (!path.isEmpty()) pixmap.save(path);
    }
}

void DetectWidget::on_btnSaveRecord_clicked()
{
    InferConfig config;
    config.imagePath = ui->txtImagePath->text();
    config.pythonModelPath = ui->txtPythonModel->text();
    config.cppModelPath = ui->txtCppModel->text();

    bool ok = false;
    if (!m_lastPythonResult.detections.isEmpty())
        ok = m_manager->saveInferRecord(config, m_lastPythonResult);
    if (!m_lastCppResult.detections.isEmpty())
        ok |= m_manager->saveInferRecord(config, m_lastCppResult);

    ui->lblStatus->setText(ok ? "推理记录已保存到数据库" : "保存失败或无结果");
}
