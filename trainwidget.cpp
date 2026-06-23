#include "trainwidget.h"
#include "ui_trainwidget.h"
#include "core/trainmanager.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QScrollBar>
#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>

TrainWidget::TrainWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::TrainWidget)
    , m_manager(new TrainManager(this))
{
    ui->setupUi(this);

    // 训练默认参数
    ui->spinEpochs->setValue(100);
    ui->spinBatch->setValue(8);
    ui->spinImgsz->setValue(640);
    ui->spinWorkers->setValue(4);
    ui->spinLR->setValue(0.001);
    ui->comboDevice->addItems({"cpu", "0", "0,1"});
    ui->comboDevice->setCurrentIndex(0);
    ui->comboOptimizer->addItems({"Adam", "SGD", "AdamW", "RMSprop"});
    ui->comboModel->addItems({"yolov8n.pt", "yolov8s.pt", "yolov8m.pt", "yolov8l.pt"});
    ui->sliderSplit->setRange(50, 95);
    ui->sliderSplit->setValue(80);

    // 量化默认参数
    ui->comboExportFormat->addItems({"onnx", "tensorrt", "torchscript"});
    ui->comboQuantPrecision->addItems({"FP16", "INT8", "无量化"});
    ui->comboQuantPrecision->setCurrentIndex(0);
    ui->comboQuantDevice->addItems({"cpu", "0", "0,1"});
    ui->comboQuantDevice->setCurrentIndex(0);

    // 训练文件需用户自行选择（路径因人而异，不设默认值）
    ui->txtDataPath->setPlaceholderText("点击浏览选择 data.yaml...");
    ui->txtPretrained->setPlaceholderText("点击浏览选择 .pt 模型...");

    // TrainManager 信号
    connect(m_manager, &TrainManager::trainingLog, this, &TrainWidget::onTrainingLog);
    connect(m_manager, &TrainManager::trainingProgress, this, &TrainWidget::onTrainingProgress);
    connect(m_manager, &TrainManager::trainingFinished, this, &TrainWidget::onTrainingFinished);
    connect(m_manager, &TrainManager::quantLog, this, &TrainWidget::onQuantLog);
    connect(m_manager, &TrainManager::quantFinished, this, &TrainWidget::onQuantFinished);

    // 参数变更时更新命令预览
    connect(ui->spinEpochs, QOverload<int>::of(&QSpinBox::valueChanged), this, &TrainWidget::updateCommandPreview);
    connect(ui->spinBatch, QOverload<int>::of(&QSpinBox::valueChanged), this, &TrainWidget::updateCommandPreview);
    connect(ui->spinLR, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &TrainWidget::updateCommandPreview);
    connect(ui->comboDevice, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TrainWidget::updateCommandPreview);
    connect(ui->comboOptimizer, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &TrainWidget::updateCommandPreview);

    // 数据集划分滑块
    connect(ui->sliderSplit, &QSlider::valueChanged, this, [=](int v) {
        ui->lblSplit->setText(QString("训练集 %1% / 验证集 %2%").arg(v).arg(100 - v));
    });
    ui->lblSplit->setText("训练集 80% / 验证集 20%");

    updateCommandPreview();
}

TrainWidget::~TrainWidget() { delete ui; }

// -------------------- 训练 --------------------
void TrainWidget::on_btnSelectData_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "选择 data.yaml", "", "YAML (*.yaml *.yml)");
    if (!path.isEmpty()) { ui->txtDataPath->setText(path); updateCommandPreview(); }
}

void TrainWidget::on_btnSelectProject_clicked()
{
    QString path = QFileDialog::getExistingDirectory(this, "选择模型保存目录");
    if (!path.isEmpty()) { ui->txtProject->setText(path); updateCommandPreview(); }
}

void TrainWidget::on_btnSelectPretrained_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "选择预训练模型", "", "模型 (*.pt)");
    if (!path.isEmpty()) { ui->txtPretrained->setText(path); updateCommandPreview(); }
}

void TrainWidget::updateCommandPreview()
{
    QString cmd = QString("python train.py --data=%1 --model=%2 "
                          "--epochs=%3 --batch=%4 --lr=%5 --optimizer=%6 --device=%7")
        .arg(ui->txtDataPath->text())
        .arg(ui->txtPretrained->text())
        .arg(ui->spinEpochs->value())
        .arg(ui->spinBatch->value())
        .arg(ui->spinLR->value(), 0, 'f', 4)
        .arg(ui->comboOptimizer->currentText())
        .arg(ui->comboDevice->currentText());
    if (!ui->txtProject->text().isEmpty())
        cmd += " --project=" + ui->txtProject->text();
    ui->txtCommand->setPlainText(cmd);
}

void TrainWidget::on_btnStart_clicked()
{
    if (ui->txtDataPath->text().isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择 data.yaml 文件");
        return;
    }

    TrainManager::TrainConfig config;
    config.dataYamlPath = ui->txtDataPath->text();
    config.pretrainedModel = ui->txtPretrained->text();
    config.projectDir = ui->txtProject->text();
    config.epochs = ui->spinEpochs->value();
    config.batchSize = ui->spinBatch->value();
    config.imgSize = ui->spinImgsz->value();
    config.workers = ui->spinWorkers->value();
    config.learningRate = ui->spinLR->value();
    config.optimizer = ui->comboOptimizer->currentText();
    config.device = ui->comboDevice->currentText();
    config.trainRatio = ui->sliderSplit->value() / 100.0;

    ui->btnStart->setEnabled(false);
    ui->btnStop->setEnabled(true);
    ui->txtTrainingLog->clear();
    ui->progressBar->setValue(0);

    m_trainStartSec = QDateTime::currentSecsSinceEpoch();
    m_manager->startTraining(config);
}

void TrainWidget::on_btnStop_clicked()
{
    m_manager->stopTraining();
}

void TrainWidget::onTrainingLog(const QString &line)
{
    ui->txtTrainingLog->append(line);
    QScrollBar *sb = ui->txtTrainingLog->verticalScrollBar();
    sb->setValue(sb->maximum());
}

void TrainWidget::onTrainingProgress(int epoch, int total, double loss)
{
    ui->progressBar->setMaximum(total);
    ui->progressBar->setValue(epoch);
    if (loss >= 0)
        ui->lblCurrentLoss->setText(QString("Epoch %1/%2  Loss: %3")
            .arg(epoch).arg(total).arg(loss, 0, 'f', 4));
}

void TrainWidget::onTrainingFinished(bool success, const QString &metricsJson, const QString &modelPath)
{
    ui->btnStart->setEnabled(true);
    ui->btnStop->setEnabled(false);
    int elapsed = QDateTime::currentSecsSinceEpoch() - m_trainStartSec;

    if (success) {
        ui->txtTrainingLog->append("\n训练完成!");
        ui->txtTrainingLog->append("模型路径: " + modelPath);
        ui->txtTrainingLog->append(QString("训练耗时: %1分%2秒").arg(elapsed / 60).arg(elapsed % 60));
        // 自动填入量化模型路径
        ui->txtQuantModel->setText(modelPath);
    } else {
        ui->txtTrainingLog->append("\n训练已停止");
    }

    // 显示指标
    if (!metricsJson.isEmpty()) {
        ui->tableMetrics->setRowCount(0);
        QJsonDocument doc = QJsonDocument::fromJson(metricsJson.toUtf8());
        if (!doc.isNull()) {
            QJsonObject obj = doc.object();
            for (auto it = obj.begin(); it != obj.end(); ++it) {
                int row = ui->tableMetrics->rowCount();
                ui->tableMetrics->insertRow(row);
                ui->tableMetrics->setItem(row, 0, new QTableWidgetItem(it.key()));
                ui->tableMetrics->setItem(row, 1, new QTableWidgetItem(it.value().toString()));
            }
        }
    }

    ui->lblModelPath->setText(modelPath);
    ui->lblTrainTime->setText(QString("%1 分 %2 秒").arg(elapsed / 60).arg(elapsed % 60));
}

void TrainWidget::on_btnSaveRecord_clicked()
{
    TrainManager::TrainConfig config;
    config.pretrainedModel = ui->txtPretrained->text();
    config.learningRate = ui->spinLR->value();
    config.epochs = ui->spinEpochs->value();
    config.batchSize = ui->spinBatch->value();
    config.imgSize = ui->spinImgsz->value();
    config.optimizer = ui->comboOptimizer->currentText();
    int elapsed = QDateTime::currentSecsSinceEpoch() - m_trainStartSec;
    bool ok = m_manager->saveTrainRecord(config, "{}", ui->lblModelPath->text(), elapsed);
    ui->txtTrainingLog->append(ok ? "训练记录已保存到数据库" : "保存训练记录失败");
}

// -------------------- 量化 --------------------
void TrainWidget::on_btnSelectQuantModel_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "选择待量化的模型", "", "PyTorch模型 (*.pt)");
    if (!path.isEmpty()) ui->txtQuantModel->setText(path);
}

void TrainWidget::on_btnQuantify_clicked()
{
    QString modelPath = ui->txtQuantModel->text();
    if (modelPath.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先选择要量化的模型文件");
        return;
    }
    ui->btnQuantify->setEnabled(false);
    ui->btnStopQuant->setEnabled(true);
    ui->txtQuantLog->clear();
    m_manager->startQuantization(
        modelPath,
        ui->comboExportFormat->currentText(),
        ui->comboQuantPrecision->currentText(),
        ui->comboQuantDevice->currentText());
}

void TrainWidget::on_btnStopQuant_clicked()
{
    m_manager->stopQuantization();
}

void TrainWidget::onQuantLog(const QString &line)
{
    ui->txtQuantLog->append(line);
    QScrollBar *sb = ui->txtQuantLog->verticalScrollBar();
    sb->setValue(sb->maximum());
}

void TrainWidget::onQuantFinished(bool success)
{
    ui->btnQuantify->setEnabled(true);
    ui->btnStopQuant->setEnabled(false);
    ui->txtQuantLog->append(success ? "\n量化/导出完成!" : "\n量化失败");
}
