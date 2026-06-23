#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class DetectWidget;
class AnnotateWidget;
class TrainWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnAnnotate_clicked();
    void on_btnTrain_clicked();
    void on_btnDetect_clicked();
    void onPageChanged(int index);

private:
    Ui::MainWindow *ui;
    DetectWidget *m_detectWidget = nullptr;
    AnnotateWidget *m_annotateWidget = nullptr;
    TrainWidget *m_trainWidget = nullptr;

    QLabel *m_statusDbLabel;
    QLabel *m_statusPosLabel;
    QLabel *m_statusZoomLabel;

    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void setNavButtonStyle(int index);
    void updateStatusDb(bool connected);
};

#endif
