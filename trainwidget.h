#ifndef TRAINWIDGET_H
#define TRAINWIDGET_H

#include <QWidget>

class TrainManager;

namespace Ui { class TrainWidget; }

class TrainWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TrainWidget(QWidget *parent = nullptr);
    ~TrainWidget();

private slots:
    void on_btnSelectData_clicked();
    void on_btnSelectProject_clicked();
    void on_btnSelectPretrained_clicked();
    void on_btnStart_clicked();
    void on_btnStop_clicked();
    void on_btnSaveRecord_clicked();
    void on_btnSelectQuantModel_clicked();
    void on_btnQuantify_clicked();
    void on_btnStopQuant_clicked();
    void onTrainingLog(const QString &line);
    void onTrainingProgress(int epoch, int total, double loss);
    void onTrainingFinished(bool success, const QString &metricsJson, const QString &modelPath);
    void onQuantLog(const QString &line);
    void onQuantFinished(bool success);
    void updateCommandPreview();

private:
    Ui::TrainWidget *ui;
    TrainManager *m_manager;
    int m_trainStartSec = 0;
};

#endif
