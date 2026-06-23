#include "core/inferencemanager.h"
#include "database/databasemanager.h"
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QProcessEnvironment>
#include <QRegularExpression>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QtMath>
#include <QDebug>

InferenceManager::InferenceManager(QObject *parent) : QObject(parent)
{
    // 从 build/xxx/ 目录向上两级到达项目根目录
    QString baseDir = QCoreApplication::applicationDirPath();
    auto findScript = [&](const QString &relativePath) -> QString {
        // 尝试相对 build 输出目录
        QString path = QDir::cleanPath(baseDir + "/../../" + relativePath);
        if (QFile::exists(path)) return QDir::toNativeSeparators(path);
        // 尝试当前工作目录（Qt Creator 默认设为项目根目录）
        path = QDir::cleanPath(QDir::currentPath() + "/" + relativePath);
        if (QFile::exists(path)) return QDir::toNativeSeparators(path);
        return QDir::toNativeSeparators(QDir::cleanPath(baseDir + "/../../" + relativePath));
    };
    m_pythonScriptPath = findScript("scripts/infer_python.py");
    m_onnxScriptPath = findScript("scripts/infer_onnx.py");
    m_cppExePath = findScript("scripts/infer_cpp/build/infer_cpp.exe");
}

InferenceManager::~InferenceManager()
{
    stopAll();
}

void InferenceManager::runPythonInference(const InferConfig &config)
{
    stopAll(); // 安全停止旧进程
    m_currentConfig = config;
    m_currentMode = "Python";
    m_process = new QProcess(this);
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &InferenceManager::onProcessFinished);
    // 设置环境变量强制 UTF-8
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert("PYTHONIOENCODING", "utf-8");
    env.insert("PYTHONUTF8", "1");
    m_process->setProcessEnvironment(env);

    QStringList args;
    args << m_pythonScriptPath
         << "--image" << config.imagePath
         << "--model" << config.pythonModelPath
         << "--conf" << QString::number(config.confidence)
         << "--iou" << QString::number(config.iouThreshold);
    emit inferenceLog("Python推理: python " + args.join(" "));
    m_process->start("python", args);
}

void InferenceManager::runCppInference(const InferConfig &config)
{
    stopAll();
    m_currentConfig = config;
    m_currentMode = "C++";
    m_process = new QProcess(this);
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, &InferenceManager::onProcessFinished);

    // 如果 C++ exe 不存在，回退到 Python + ONNX Runtime
    if (QFile::exists(m_cppExePath)) {
        QStringList args;
        args << "--model" << config.cppModelPath
             << "--image" << config.imagePath
             << "--conf" << QString::number(config.confidence)
             << "--iou" << QString::number(config.iouThreshold);
        emit inferenceLog("C++推理: " + m_cppExePath + " " + args.join(" "));
        m_process->start(m_cppExePath, args);
    } else {
        QStringList args;
        args << m_onnxScriptPath
             << "--model" << config.cppModelPath
             << "--image" << config.imagePath
             << "--conf" << QString::number(config.confidence)
             << "--iou" << QString::number(config.iouThreshold);
        emit inferenceLog("ONNX推理(Python): python " + args.join(" "));
        QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
        env.insert("PYTHONIOENCODING", "utf-8");
        env.insert("PYTHONUTF8", "1");
        m_process->setProcessEnvironment(env);
        m_process->start("python", args);
    }
}

void InferenceManager::stopAll()
{
    if (m_process) {
        disconnect(m_process, nullptr, this, nullptr); // 断开所有信号，防止野回调
        if (m_process->state() != QProcess::NotRunning) {
            m_process->terminate();
            if (!m_process->waitForFinished(3000)) {
                m_process->kill();
                m_process->waitForFinished(1000);
            }
        }
        m_process->deleteLater();
        m_process = nullptr;
    }
}

bool InferenceManager::isRunning() const { return m_process && m_process->state() == QProcess::Running; }

void InferenceManager::onProcessFinished(int exitCode, QProcess::ExitStatus)
{
    QProcess *proc = qobject_cast<QProcess*>(sender());
    if (!proc || proc != m_process) return; // 忽略旧进程信号

    QByteArray output = proc->readAllStandardOutput();
    QByteArray err = proc->readAllStandardError();
    if (!err.isEmpty()) {
        // 尝试多种编码解码错误信息
        QString errStr = QString::fromUtf8(err);
        if (errStr.toUtf8() != err)
            errStr = QString::fromLocal8Bit(err);
        emit inferenceError(errStr);
    }
    InferResult result = parseOutput(output, m_currentMode);
    if (!result.detections.isEmpty() || !result.annotatedImagePath.isEmpty()) {
        emit inferenceResult(result);
    } else if (exitCode != 0) {
        emit inferenceError(QString("推理进程退出码: %1").arg(exitCode));
    }
}

InferResult InferenceManager::parseOutput(const QByteArray &output, const QString &mode)
{
    InferResult result;
    result.mode = mode;
    if (output.isEmpty()) return result;

    // 尝试 UTF-8，失败则尝试本地编码
    QString text = QString::fromUtf8(output);
    if (text.toUtf8() != output)
        text = QString::fromLocal8Bit(output);

    QRegularExpression re(R"(<<<JSON_START>>>\s*(.*?)\s*<<<JSON_END>>>)",
                          QRegularExpression::DotMatchesEverythingOption);
    auto match = re.match(text);
    if (!match.hasMatch()) {
        qWarning() << "Failed to parse JSON from output:" << text.left(200);
        return result;
    }
    QJsonDocument doc = QJsonDocument::fromJson(match.captured(1).toUtf8());
    if (doc.isNull()) return result;
    QJsonObject obj = doc.object();
    result.inferenceTimeMs = obj["time_ms"].toInt();
    result.annotatedImagePath = obj["annotated_image"].toString();
    for (const auto &v : obj["detections"].toArray()) {
        auto d = v.toObject();
        Detection det;
        det.className = d["class"].toString();
        det.confidence = qBound(0.0, d["confidence"].toDouble(), 1.0);
        auto bbox = d["bbox"].toArray();
        if (bbox.size() == 4) {
            double x1 = bbox[0].toDouble(), y1 = bbox[1].toDouble();
            double x2 = bbox[2].toDouble(), y2 = bbox[3].toDouble();
            // 防止 NaN/Inf 导致的崩溃
            if (qIsFinite(x1) && qIsFinite(y1) && qIsFinite(x2) && qIsFinite(y2)) {
                det.bbox = QRectF(x1, y1, qMax(0.0, x2 - x1), qMax(0.0, y2 - y1));
            }
        }
        if (det.bbox.isValid() && !det.className.isEmpty())
            result.detections.append(det);
    }
    return result;
}

bool InferenceManager::saveInferRecord(const InferConfig &config, const InferResult &result)
{
    InferRecordInfo record;
    record.imagePath = config.imagePath;
    record.modelPath = (result.mode == "Python") ? config.pythonModelPath : config.cppModelPath;
    record.mode = result.mode;
    record.inferenceTimeMs = result.inferenceTimeMs;
    QJsonObject json;
    QJsonArray arr;
    for (const auto &d : result.detections) {
        QJsonObject dobj;
        dobj["class"] = d.className;
        dobj["confidence"] = d.confidence;
        QJsonArray bbox;
        bbox.append(d.bbox.x()); bbox.append(d.bbox.y());
        bbox.append(d.bbox.width()); bbox.append(d.bbox.height());
        dobj["bbox"] = bbox;
        arr.append(dobj);
    }
    json["detections"] = arr;
    json["count"] = result.detections.size();
    record.resultJson = QJsonDocument(json).toJson(QJsonDocument::Compact);
    return DatabaseManager::instance().saveInferRecord(record) > 0;
}
