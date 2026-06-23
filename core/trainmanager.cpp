#include "core/trainmanager.h"
#include "database/databasemanager.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QJsonDocument>
#include <QJsonObject>
#include <QCoreApplication>
#include <QDebug>

TrainManager::TrainManager(QObject *parent) : QObject(parent)
{
    // 从 build/xxx/ 向上两级到项目根目录
    QString baseDir = QCoreApplication::applicationDirPath();
    QString relativePath = "scripts/train.py";
    QString path1 = QDir::cleanPath(baseDir + "/../../" + relativePath);
    QString path2 = QDir::cleanPath(QDir::currentPath() + "/" + relativePath);
    if (QFile::exists(path1))
        m_trainScriptPath = QDir::toNativeSeparators(path1);
    else if (QFile::exists(path2))
        m_trainScriptPath = QDir::toNativeSeparators(path2);
    else
        m_trainScriptPath = "scripts/train.py"; // 最终fallback
}

void TrainManager::startTraining(const TrainConfig &config)
{
    // 前置检查
    if (!QFile::exists(m_trainScriptPath)) {
        emit trainingLog("错误: 训练脚本不存在: " + m_trainScriptPath);
        emit trainingFinished(false, "", "");
        return;
    }
    if (!QFile::exists(config.dataYamlPath)) {
        emit trainingLog("错误: data.yaml 不存在: " + config.dataYamlPath);
        emit trainingFinished(false, "", "");
        return;
    }
    if (!QFile::exists(config.pretrainedModel)) {
        emit trainingLog("错误: 预训练模型不存在: " + config.pretrainedModel);
        emit trainingFinished(false, "", "");
        return;
    }

    if (m_trainProcess) { m_trainProcess->kill(); m_trainProcess->deleteLater(); }
    m_config = config;
    m_trainProcess = new QProcess(this);
    connect(m_trainProcess, &QProcess::readyReadStandardOutput, this, &TrainManager::onTrainOutput);
    connect(m_trainProcess, &QProcess::readyReadStandardError, this, &TrainManager::onTrainOutput);
    connect(m_trainProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &TrainManager::onTrainFinished);
    QStringList args;
    args << m_trainScriptPath
         << "--data" << config.dataYamlPath
         << "--model" << config.pretrainedModel
         << "--epochs" << QString::number(config.epochs)
         << "--batch" << QString::number(config.batchSize)
         << "--imgsz" << QString::number(config.imgSize)
         << "--lr" << QString::number(config.learningRate)
         << "--optimizer" << config.optimizer
         << "--device" << config.device
         << "--workers" << QString::number(config.workers);
    if (!config.projectDir.isEmpty()) args << "--project" << config.projectDir;
    emit trainingLog("启动训练: python " + args.join(" "));
    m_trainProcess->start("python", args);
}

void TrainManager::stopTraining()
{
    if (m_trainProcess && m_trainProcess->state() == QProcess::Running) {
        m_trainProcess->terminate();
        if (!m_trainProcess->waitForFinished(3000)) m_trainProcess->kill();
        emit trainingLog("\n训练已手动停止");
    }
}

bool TrainManager::isTraining() const { return m_trainProcess && m_trainProcess->state() == QProcess::Running; }

void TrainManager::startQuantization(const QString &modelPath, const QString &format,
                                      const QString &precision, const QString &device)
{
    if (!QFile::exists(modelPath)) {
        emit quantLog("错误: 模型文件不存在: " + modelPath);
        emit quantFinished(false);
        return;
    }

    if (m_quantProcess) { m_quantProcess->kill(); m_quantProcess->deleteLater(); }
    m_quantProcess = new QProcess(this);
    connect(m_quantProcess, &QProcess::readyReadStandardOutput, this, &TrainManager::onQuantOutput);
    connect(m_quantProcess, &QProcess::readyReadStandardError, this, &TrainManager::onQuantOutput);
    connect(m_quantProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &TrainManager::onQuantFinished);

    QStringList args;
    args << "export"
         << "model=" + modelPath
         << "format=" + format
         << "device=" + device
         << "imgsz=" + QString::number(m_config.imgSize);

    // FP16 仅 GPU 可用；CPU 自动降级为 FP32
    if (precision == "FP16") {
        if (device == "cpu") {
            emit quantLog("警告: FP16 仅支持 GPU，已自动切换为 FP32 (无量化)");
        } else {
            args << "half=True";
        }
    } else if (precision == "INT8") {
        args << "int8=True";
        if (!m_config.dataYamlPath.isEmpty()) {
            args << "data=" + m_config.dataYamlPath;
        } else {
            emit quantLog("警告: INT8 量化需要 data.yaml 进行校准，请先在训练配置中选择 data.yaml");
        }
    }

    emit quantLog("执行: yolo " + args.join(" "));
    m_quantProcess->start("yolo", args);
}

void TrainManager::stopQuantization()
{
    if (m_quantProcess && m_quantProcess->state() == QProcess::Running) {
        m_quantProcess->terminate();
        if (!m_quantProcess->waitForFinished(3000)) m_quantProcess->kill();
    }
}

bool TrainManager::isQuantizing() const { return m_quantProcess && m_quantProcess->state() == QProcess::Running; }

void TrainManager::onTrainOutput()
{
    // 分别读取 stdout 和 stderr（YOLO 大部分日志走 stderr）
    QString out = QString::fromUtf8(m_trainProcess->readAllStandardOutput());
    QString err = QString::fromUtf8(m_trainProcess->readAllStandardError());

    auto processLines = [this](const QString &text, const QString &prefix) {
        if (text.isEmpty()) return;
        // 按行分割，处理 \r (tqdm 进度条) 和 \n
        QString cleaned = text;
        cleaned.replace('\r', '\n');  // tqdm 回车转换行
        const QStringList lines = cleaned.split('\n', Qt::SkipEmptyParts);
        for (QString line : lines) {
            line = line.trimmed();
            if (line.isEmpty()) continue;
            emit trainingLog(prefix + line);
            parseTrainLine(line);
        }
    };

    processLines(out, QString());
    processLines(err, QString());
}

void TrainManager::parseTrainLine(const QString &line)
{
    QRegularExpression epochRe(R"(Epoch\s+(\d+)/(\d+))");
    auto match = epochRe.match(line);
    if (match.hasMatch()) {
        m_currentEpoch = match.captured(1).toInt();
        emit trainingProgress(m_currentEpoch, match.captured(2).toInt(), -1);
    }
    QRegularExpression lossRe(R"(loss[:=]\s*([\d.]+))");
    auto lm = lossRe.match(line);
    if (lm.hasMatch()) emit trainingProgress(m_currentEpoch, m_config.epochs, lm.captured(1).toDouble());
}

void TrainManager::onTrainFinished(int exitCode, QProcess::ExitStatus)
{
    // 读取剩余输出
    QString remaining = QString::fromUtf8(m_trainProcess->readAllStandardOutput());
    QString errRemaining = QString::fromUtf8(m_trainProcess->readAllStandardError());
    if (!remaining.isEmpty()) emit trainingLog(remaining.trimmed());
    if (!errRemaining.isEmpty()) emit trainingLog(errRemaining.trimmed());

    bool success = (exitCode == 0);
    QString project = m_config.projectDir.isEmpty() ? QDir::currentPath() + "/runs/detect/train" : m_config.projectDir;
    QString modelPath = project + "/weights/best.pt";

    if (success) {
        emit trainingLog(QString("\n✅ 训练完成! 模型: %1").arg(modelPath));
    } else {
        emit trainingLog(QString("\n❌ 训练失败，退出码: %1").arg(exitCode));
        emit trainingLog("请检查: data.yaml路径、模型路径、Python/ultralytics环境");
    }

    emit trainingFinished(success, success ? "{\"status\":\"completed\"}" : "", modelPath);
}

void TrainManager::onQuantOutput()
{
    emit quantLog(QString::fromUtf8(m_quantProcess->readAll()).trimmed());
}

void TrainManager::onQuantFinished(int exitCode, QProcess::ExitStatus)
{
    emit quantFinished(exitCode == 0);
}

bool TrainManager::saveTrainRecord(const TrainConfig &config, const QString &metricsJson,
                                    const QString &modelPath, int trainTimeSec)
{
    TrainRecordInfo record;
    record.modelName = QFileInfo(config.pretrainedModel).fileName();
    record.modelPath = modelPath;
    record.metricsJson = metricsJson;
    record.trainTimeSec = trainTimeSec;
    QJsonObject params;
    params["learning_rate"] = config.learningRate;
    params["epochs"] = config.epochs;
    params["batch"] = config.batchSize;
    params["imgsz"] = config.imgSize;
    params["optimizer"] = config.optimizer;
    record.paramsJson = QJsonDocument(params).toJson(QJsonDocument::Compact);
    return DatabaseManager::instance().saveTrainRecord(record) > 0;
}
