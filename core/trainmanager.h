#ifndef TRAINMANAGER_H
#define TRAINMANAGER_H
#include <QObject>
#include <QProcess>
#include <QJsonObject>

class TrainManager : public QObject
{
    Q_OBJECT
public:
    struct TrainConfig {
        QString dataYamlPath = "D:/PythonProject/data/data.yaml";
        QString pretrainedModel = "D:/PythonProject/yolov8.pt";
        QString projectDir;
        double learningRate = 0.001;
        int epochs = 100;
        int batchSize = 8;
        int imgSize = 640;
        int workers = 4;
        QString device = "cpu";
        QString optimizer = "Adam";
        double trainRatio = 0.8;
    };
    explicit TrainManager(QObject *parent = nullptr);
    void startTraining(const TrainConfig &config);
    void stopTraining();
    bool isTraining() const;
    void startQuantization(const QString &modelPath, const QString &format,
                           const QString &precision, const QString &device);
    void stopQuantization();
    bool isQuantizing() const;
    bool saveTrainRecord(const TrainConfig &config, const QString &metricsJson,
                         const QString &modelPath, int trainTimeSec);

signals:
    void trainingLog(const QString &line);
    void trainingProgress(int epoch, int total, double loss);
    void trainingFinished(bool success, const QString &metricsJson, const QString &modelPath);
    void quantLog(const QString &line);
    void quantFinished(bool success);

private slots:
    void onTrainOutput();
    void onTrainFinished(int exitCode, QProcess::ExitStatus status);
    void onQuantOutput();
    void onQuantFinished(int exitCode, QProcess::ExitStatus status);

private:
    QProcess *m_trainProcess = nullptr;
    QProcess *m_quantProcess = nullptr;
    TrainConfig m_config;
    int m_currentEpoch = 0;
    QString m_trainScriptPath;
    void parseTrainLine(const QString &line);
};
#endif
