#ifndef DETECTWIDGET_H
#define DETECTWIDGET_H

#include <QWidget>
#include <QTimer>
#include "core/inferencemanager.h"

class ImageViewer;

namespace Ui { class DetectWidget; }

class DetectWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DetectWidget(QWidget *parent = nullptr);
    ~DetectWidget();
    ImageViewer* imageViewer() const;

private slots:
    void on_btnSelectImage_clicked();
    void on_btnSelectPythonModel_clicked();
    void on_btnSelectCppModel_clicked();
    void on_btnPythonInfer_clicked();
    void on_btnCppInfer_clicked();
    void on_btnSaveResult_clicked();
    void on_btnSaveRecord_clicked();
    void onInferenceResult(const InferResult &result);
    void onInferenceLog(const QString &line);
    void onInferenceError(const QString &error);

private:
    Ui::DetectWidget *ui;
    InferenceManager *m_manager;
    ImageViewer *m_viewer;
    InferResult m_lastPythonResult;
    InferResult m_lastCppResult;

    void showResultOnViewer(const InferResult &result, const QColor &color);
    void updateResultTable(const InferResult &result);
    void drawComparison();
};

#endif
