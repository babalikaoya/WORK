#ifndef INFERENCEMANAGER_H
#define INFERENCEMANAGER_H
#include <QObject>
#include <QProcess>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QRectF>

struct Detection {
    QString className;
    double confidence;
    QRectF bbox;
};

struct InferConfig {
    QString imagePath;
    QString pythonModelPath;
    QString cppModelPath;
    double confidence = 0.25;
    double iouThreshold = 0.45;
};

struct InferResult {
    QString mode;
    QList<Detection> detections;
    int inferenceTimeMs = 0;
    QString annotatedImagePath;
};

class InferenceManager : public QObject
{
    Q_OBJECT
public:
    explicit InferenceManager(QObject *parent = nullptr);
    ~InferenceManager();
    void runPythonInference(const InferConfig &config);
    void runCppInference(const InferConfig &config);
    void stopAll();
    bool isRunning() const;
    bool saveInferRecord(const InferConfig &config, const InferResult &result);

signals:
    void inferenceResult(const InferResult &result);
    void inferenceLog(const QString &line);
    void inferenceError(const QString &error);

private slots:
    void onProcessFinished(int exitCode, QProcess::ExitStatus status);

private:
    QProcess *m_process = nullptr;
    InferConfig m_currentConfig;
    QString m_currentMode;
    QString m_pythonScriptPath;
    QString m_onnxScriptPath;
    QString m_cppExePath;
    InferResult parseOutput(const QByteArray &output, const QString &mode);
};
#endif
