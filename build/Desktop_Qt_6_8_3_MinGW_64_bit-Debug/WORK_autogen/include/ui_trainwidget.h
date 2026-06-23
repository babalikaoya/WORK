/********************************************************************************
** Form generated from reading UI file 'trainwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TRAINWIDGET_H
#define UI_TRAINWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TrainWidget
{
public:
    QHBoxLayout *mainHLayout;
    QScrollArea *scrollLeft;
    QWidget *leftPanel;
    QVBoxLayout *leftLayout;
    QGroupBox *groupData;
    QVBoxLayout *vboxLayout;
    QHBoxLayout *hboxLayout;
    QLabel *lbData;
    QLineEdit *txtDataPath;
    QPushButton *btnSelectData;
    QHBoxLayout *hboxLayout1;
    QLabel *lbSplit;
    QSlider *sliderSplit;
    QLabel *lblSplit;
    QGroupBox *groupModel;
    QVBoxLayout *vboxLayout1;
    QHBoxLayout *hboxLayout2;
    QLabel *lbPretrained;
    QComboBox *comboModel;
    QHBoxLayout *hboxLayout3;
    QLineEdit *txtPretrained;
    QPushButton *btnSelectPretrained;
    QGroupBox *groupParams;
    QGridLayout *paramsGrid;
    QLabel *lbEpochs;
    QSpinBox *spinEpochs;
    QLabel *lbBatch;
    QSpinBox *spinBatch;
    QLabel *lbLR;
    QDoubleSpinBox *spinLR;
    QLabel *lbOptimizer;
    QComboBox *comboOptimizer;
    QLabel *lbImgsz;
    QSpinBox *spinImgsz;
    QLabel *lbDevice;
    QComboBox *comboDevice;
    QLabel *lbWorkers;
    QSpinBox *spinWorkers;
    QGroupBox *groupOutput;
    QVBoxLayout *vboxLayout2;
    QHBoxLayout *hboxLayout4;
    QLabel *lbProject;
    QLineEdit *txtProject;
    QPushButton *btnSelectProject;
    QGroupBox *groupCmd;
    QVBoxLayout *vboxLayout3;
    QTextEdit *txtCommand;
    QHBoxLayout *hboxLayout5;
    QPushButton *btnStart;
    QPushButton *btnStop;
    QProgressBar *progressBar;
    QLabel *lblCurrentLoss;
    QGroupBox *groupQuant;
    QVBoxLayout *vboxLayout4;
    QHBoxLayout *hboxLayout6;
    QLineEdit *txtQuantModel;
    QPushButton *btnSelectQuantModel;
    QHBoxLayout *hboxLayout7;
    QLabel *lbFormat;
    QComboBox *comboExportFormat;
    QLabel *lbPrecision;
    QComboBox *comboQuantPrecision;
    QHBoxLayout *hboxLayout8;
    QLabel *lbQuantDev;
    QComboBox *comboQuantDevice;
    QHBoxLayout *hboxLayout9;
    QPushButton *btnQuantify;
    QPushButton *btnStopQuant;
    QPushButton *btnSaveRecord;
    QSpacerItem *vSpacer;
    QTabWidget *tabWidget;
    QWidget *trainTab;
    QVBoxLayout *vboxLayout5;
    QTextEdit *txtTrainingLog;
    QWidget *quantTab;
    QVBoxLayout *vboxLayout6;
    QTextEdit *txtQuantLog;
    QWidget *metricsTab;
    QVBoxLayout *vboxLayout7;
    QTableWidget *tableMetrics;
    QFormLayout *formLayout;
    QLabel *lbModelPathLabel;
    QLabel *lblModelPath;
    QLabel *lbTrainTimeLabel;
    QLabel *lblTrainTime;

    void setupUi(QWidget *TrainWidget)
    {
        if (TrainWidget->objectName().isEmpty())
            TrainWidget->setObjectName("TrainWidget");
        TrainWidget->resize(1300, 720);
        mainHLayout = new QHBoxLayout(TrainWidget);
        mainHLayout->setObjectName("mainHLayout");
        scrollLeft = new QScrollArea(TrainWidget);
        scrollLeft->setObjectName("scrollLeft");
        scrollLeft->setMinimumSize(QSize(350, 0));
        scrollLeft->setMaximumSize(QSize(380, 16777215));
        scrollLeft->setWidgetResizable(true);
        leftPanel = new QWidget();
        leftPanel->setObjectName("leftPanel");
        leftLayout = new QVBoxLayout(leftPanel);
        leftLayout->setObjectName("leftLayout");
        groupData = new QGroupBox(leftPanel);
        groupData->setObjectName("groupData");
        vboxLayout = new QVBoxLayout(groupData);
        vboxLayout->setObjectName("vboxLayout");
        hboxLayout = new QHBoxLayout();
        hboxLayout->setObjectName("hboxLayout");
        lbData = new QLabel(groupData);
        lbData->setObjectName("lbData");

        hboxLayout->addWidget(lbData);

        txtDataPath = new QLineEdit(groupData);
        txtDataPath->setObjectName("txtDataPath");
        txtDataPath->setReadOnly(true);

        hboxLayout->addWidget(txtDataPath);

        btnSelectData = new QPushButton(groupData);
        btnSelectData->setObjectName("btnSelectData");

        hboxLayout->addWidget(btnSelectData);


        vboxLayout->addLayout(hboxLayout);

        hboxLayout1 = new QHBoxLayout();
        hboxLayout1->setObjectName("hboxLayout1");
        lbSplit = new QLabel(groupData);
        lbSplit->setObjectName("lbSplit");

        hboxLayout1->addWidget(lbSplit);

        sliderSplit = new QSlider(groupData);
        sliderSplit->setObjectName("sliderSplit");
        sliderSplit->setOrientation(Qt::Horizontal);

        hboxLayout1->addWidget(sliderSplit);

        lblSplit = new QLabel(groupData);
        lblSplit->setObjectName("lblSplit");

        hboxLayout1->addWidget(lblSplit);


        vboxLayout->addLayout(hboxLayout1);


        leftLayout->addWidget(groupData);

        groupModel = new QGroupBox(leftPanel);
        groupModel->setObjectName("groupModel");
        vboxLayout1 = new QVBoxLayout(groupModel);
        vboxLayout1->setObjectName("vboxLayout1");
        hboxLayout2 = new QHBoxLayout();
        hboxLayout2->setObjectName("hboxLayout2");
        lbPretrained = new QLabel(groupModel);
        lbPretrained->setObjectName("lbPretrained");

        hboxLayout2->addWidget(lbPretrained);

        comboModel = new QComboBox(groupModel);
        comboModel->setObjectName("comboModel");

        hboxLayout2->addWidget(comboModel);


        vboxLayout1->addLayout(hboxLayout2);

        hboxLayout3 = new QHBoxLayout();
        hboxLayout3->setObjectName("hboxLayout3");
        txtPretrained = new QLineEdit(groupModel);
        txtPretrained->setObjectName("txtPretrained");

        hboxLayout3->addWidget(txtPretrained);

        btnSelectPretrained = new QPushButton(groupModel);
        btnSelectPretrained->setObjectName("btnSelectPretrained");

        hboxLayout3->addWidget(btnSelectPretrained);


        vboxLayout1->addLayout(hboxLayout3);


        leftLayout->addWidget(groupModel);

        groupParams = new QGroupBox(leftPanel);
        groupParams->setObjectName("groupParams");
        paramsGrid = new QGridLayout(groupParams);
        paramsGrid->setObjectName("paramsGrid");
        lbEpochs = new QLabel(groupParams);
        lbEpochs->setObjectName("lbEpochs");

        paramsGrid->addWidget(lbEpochs, 0, 0, 1, 1);

        spinEpochs = new QSpinBox(groupParams);
        spinEpochs->setObjectName("spinEpochs");
        spinEpochs->setMinimum(1);
        spinEpochs->setMaximum(1000);

        paramsGrid->addWidget(spinEpochs, 0, 1, 1, 1);

        lbBatch = new QLabel(groupParams);
        lbBatch->setObjectName("lbBatch");

        paramsGrid->addWidget(lbBatch, 1, 0, 1, 1);

        spinBatch = new QSpinBox(groupParams);
        spinBatch->setObjectName("spinBatch");
        spinBatch->setMinimum(1);
        spinBatch->setMaximum(128);

        paramsGrid->addWidget(spinBatch, 1, 1, 1, 1);

        lbLR = new QLabel(groupParams);
        lbLR->setObjectName("lbLR");

        paramsGrid->addWidget(lbLR, 2, 0, 1, 1);

        spinLR = new QDoubleSpinBox(groupParams);
        spinLR->setObjectName("spinLR");
        spinLR->setDecimals(4);
        spinLR->setSingleStep(0);
        spinLR->setMinimum(0.000100000000000);
        spinLR->setMaximum(1.000000000000000);
        spinLR->setValue(0.001000000000000);

        paramsGrid->addWidget(spinLR, 2, 1, 1, 1);

        lbOptimizer = new QLabel(groupParams);
        lbOptimizer->setObjectName("lbOptimizer");

        paramsGrid->addWidget(lbOptimizer, 3, 0, 1, 1);

        comboOptimizer = new QComboBox(groupParams);
        comboOptimizer->setObjectName("comboOptimizer");

        paramsGrid->addWidget(comboOptimizer, 3, 1, 1, 1);

        lbImgsz = new QLabel(groupParams);
        lbImgsz->setObjectName("lbImgsz");

        paramsGrid->addWidget(lbImgsz, 4, 0, 1, 1);

        spinImgsz = new QSpinBox(groupParams);
        spinImgsz->setObjectName("spinImgsz");
        spinImgsz->setMinimum(320);
        spinImgsz->setMaximum(1920);

        paramsGrid->addWidget(spinImgsz, 4, 1, 1, 1);

        lbDevice = new QLabel(groupParams);
        lbDevice->setObjectName("lbDevice");

        paramsGrid->addWidget(lbDevice, 5, 0, 1, 1);

        comboDevice = new QComboBox(groupParams);
        comboDevice->setObjectName("comboDevice");

        paramsGrid->addWidget(comboDevice, 5, 1, 1, 1);

        lbWorkers = new QLabel(groupParams);
        lbWorkers->setObjectName("lbWorkers");

        paramsGrid->addWidget(lbWorkers, 6, 0, 1, 1);

        spinWorkers = new QSpinBox(groupParams);
        spinWorkers->setObjectName("spinWorkers");
        spinWorkers->setMinimum(0);
        spinWorkers->setMaximum(32);

        paramsGrid->addWidget(spinWorkers, 6, 1, 1, 1);


        leftLayout->addWidget(groupParams);

        groupOutput = new QGroupBox(leftPanel);
        groupOutput->setObjectName("groupOutput");
        vboxLayout2 = new QVBoxLayout(groupOutput);
        vboxLayout2->setObjectName("vboxLayout2");
        hboxLayout4 = new QHBoxLayout();
        hboxLayout4->setObjectName("hboxLayout4");
        lbProject = new QLabel(groupOutput);
        lbProject->setObjectName("lbProject");

        hboxLayout4->addWidget(lbProject);

        txtProject = new QLineEdit(groupOutput);
        txtProject->setObjectName("txtProject");

        hboxLayout4->addWidget(txtProject);

        btnSelectProject = new QPushButton(groupOutput);
        btnSelectProject->setObjectName("btnSelectProject");

        hboxLayout4->addWidget(btnSelectProject);


        vboxLayout2->addLayout(hboxLayout4);


        leftLayout->addWidget(groupOutput);

        groupCmd = new QGroupBox(leftPanel);
        groupCmd->setObjectName("groupCmd");
        vboxLayout3 = new QVBoxLayout(groupCmd);
        vboxLayout3->setObjectName("vboxLayout3");
        txtCommand = new QTextEdit(groupCmd);
        txtCommand->setObjectName("txtCommand");
        txtCommand->setMaximumHeight(60);
        txtCommand->setReadOnly(false);

        vboxLayout3->addWidget(txtCommand);


        leftLayout->addWidget(groupCmd);

        hboxLayout5 = new QHBoxLayout();
        hboxLayout5->setObjectName("hboxLayout5");
        btnStart = new QPushButton(leftPanel);
        btnStart->setObjectName("btnStart");
        btnStart->setMinimumHeight(45);

        hboxLayout5->addWidget(btnStart);

        btnStop = new QPushButton(leftPanel);
        btnStop->setObjectName("btnStop");
        btnStop->setEnabled(false);
        btnStop->setMinimumHeight(45);

        hboxLayout5->addWidget(btnStop);


        leftLayout->addLayout(hboxLayout5);

        progressBar = new QProgressBar(leftPanel);
        progressBar->setObjectName("progressBar");

        leftLayout->addWidget(progressBar);

        lblCurrentLoss = new QLabel(leftPanel);
        lblCurrentLoss->setObjectName("lblCurrentLoss");

        leftLayout->addWidget(lblCurrentLoss);

        groupQuant = new QGroupBox(leftPanel);
        groupQuant->setObjectName("groupQuant");
        vboxLayout4 = new QVBoxLayout(groupQuant);
        vboxLayout4->setObjectName("vboxLayout4");
        hboxLayout6 = new QHBoxLayout();
        hboxLayout6->setObjectName("hboxLayout6");
        txtQuantModel = new QLineEdit(groupQuant);
        txtQuantModel->setObjectName("txtQuantModel");

        hboxLayout6->addWidget(txtQuantModel);

        btnSelectQuantModel = new QPushButton(groupQuant);
        btnSelectQuantModel->setObjectName("btnSelectQuantModel");

        hboxLayout6->addWidget(btnSelectQuantModel);


        vboxLayout4->addLayout(hboxLayout6);

        hboxLayout7 = new QHBoxLayout();
        hboxLayout7->setObjectName("hboxLayout7");
        lbFormat = new QLabel(groupQuant);
        lbFormat->setObjectName("lbFormat");

        hboxLayout7->addWidget(lbFormat);

        comboExportFormat = new QComboBox(groupQuant);
        comboExportFormat->setObjectName("comboExportFormat");

        hboxLayout7->addWidget(comboExportFormat);

        lbPrecision = new QLabel(groupQuant);
        lbPrecision->setObjectName("lbPrecision");

        hboxLayout7->addWidget(lbPrecision);

        comboQuantPrecision = new QComboBox(groupQuant);
        comboQuantPrecision->setObjectName("comboQuantPrecision");

        hboxLayout7->addWidget(comboQuantPrecision);


        vboxLayout4->addLayout(hboxLayout7);

        hboxLayout8 = new QHBoxLayout();
        hboxLayout8->setObjectName("hboxLayout8");
        lbQuantDev = new QLabel(groupQuant);
        lbQuantDev->setObjectName("lbQuantDev");

        hboxLayout8->addWidget(lbQuantDev);

        comboQuantDevice = new QComboBox(groupQuant);
        comboQuantDevice->setObjectName("comboQuantDevice");

        hboxLayout8->addWidget(comboQuantDevice);


        vboxLayout4->addLayout(hboxLayout8);

        hboxLayout9 = new QHBoxLayout();
        hboxLayout9->setObjectName("hboxLayout9");
        btnQuantify = new QPushButton(groupQuant);
        btnQuantify->setObjectName("btnQuantify");

        hboxLayout9->addWidget(btnQuantify);

        btnStopQuant = new QPushButton(groupQuant);
        btnStopQuant->setObjectName("btnStopQuant");
        btnStopQuant->setEnabled(false);

        hboxLayout9->addWidget(btnStopQuant);


        vboxLayout4->addLayout(hboxLayout9);


        leftLayout->addWidget(groupQuant);

        btnSaveRecord = new QPushButton(leftPanel);
        btnSaveRecord->setObjectName("btnSaveRecord");

        leftLayout->addWidget(btnSaveRecord);

        vSpacer = new QSpacerItem(0, 0, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        leftLayout->addItem(vSpacer);

        scrollLeft->setWidget(leftPanel);

        mainHLayout->addWidget(scrollLeft);

        tabWidget = new QTabWidget(TrainWidget);
        tabWidget->setObjectName("tabWidget");
        trainTab = new QWidget();
        trainTab->setObjectName("trainTab");
        vboxLayout5 = new QVBoxLayout(trainTab);
        vboxLayout5->setObjectName("vboxLayout5");
        txtTrainingLog = new QTextEdit(trainTab);
        txtTrainingLog->setObjectName("txtTrainingLog");
        txtTrainingLog->setReadOnly(true);

        vboxLayout5->addWidget(txtTrainingLog);

        tabWidget->addTab(trainTab, QString());
        quantTab = new QWidget();
        quantTab->setObjectName("quantTab");
        vboxLayout6 = new QVBoxLayout(quantTab);
        vboxLayout6->setObjectName("vboxLayout6");
        txtQuantLog = new QTextEdit(quantTab);
        txtQuantLog->setObjectName("txtQuantLog");
        txtQuantLog->setReadOnly(true);

        vboxLayout6->addWidget(txtQuantLog);

        tabWidget->addTab(quantTab, QString());
        metricsTab = new QWidget();
        metricsTab->setObjectName("metricsTab");
        vboxLayout7 = new QVBoxLayout(metricsTab);
        vboxLayout7->setObjectName("vboxLayout7");
        tableMetrics = new QTableWidget(metricsTab);
        if (tableMetrics->columnCount() < 2)
            tableMetrics->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableMetrics->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableMetrics->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        tableMetrics->setObjectName("tableMetrics");
        tableMetrics->setColumnCount(2);
        tableMetrics->horizontalHeader()->setVisible(true);

        vboxLayout7->addWidget(tableMetrics);

        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        lbModelPathLabel = new QLabel(metricsTab);
        lbModelPathLabel->setObjectName("lbModelPathLabel");

        formLayout->setWidget(0, QFormLayout::LabelRole, lbModelPathLabel);

        lblModelPath = new QLabel(metricsTab);
        lblModelPath->setObjectName("lblModelPath");

        formLayout->setWidget(0, QFormLayout::LabelRole, lblModelPath);

        lbTrainTimeLabel = new QLabel(metricsTab);
        lbTrainTimeLabel->setObjectName("lbTrainTimeLabel");

        formLayout->setWidget(1, QFormLayout::LabelRole, lbTrainTimeLabel);

        lblTrainTime = new QLabel(metricsTab);
        lblTrainTime->setObjectName("lblTrainTime");

        formLayout->setWidget(1, QFormLayout::LabelRole, lblTrainTime);


        vboxLayout7->addLayout(formLayout);

        tabWidget->addTab(metricsTab, QString());

        mainHLayout->addWidget(tabWidget);


        retranslateUi(TrainWidget);

        QMetaObject::connectSlotsByName(TrainWidget);
    } // setupUi

    void retranslateUi(QWidget *TrainWidget)
    {
        groupData->setTitle(QCoreApplication::translate("TrainWidget", "\346\225\260\346\215\256\351\205\215\347\275\256", nullptr));
        lbData->setText(QCoreApplication::translate("TrainWidget", "data.yaml:", nullptr));
        btnSelectData->setText(QCoreApplication::translate("TrainWidget", "\346\265\217\350\247\210", nullptr));
        lbSplit->setText(QCoreApplication::translate("TrainWidget", "\346\225\260\346\215\256\351\233\206\345\210\222\345\210\206:", nullptr));
        lblSplit->setText(QCoreApplication::translate("TrainWidget", "80/20", nullptr));
        groupModel->setTitle(QCoreApplication::translate("TrainWidget", "\346\250\241\345\236\213\351\205\215\347\275\256", nullptr));
        lbPretrained->setText(QCoreApplication::translate("TrainWidget", "\351\242\204\350\256\255\347\273\203:", nullptr));
        txtPretrained->setPlaceholderText(QCoreApplication::translate("TrainWidget", "\346\210\226\350\207\252\345\256\232\344\271\211pt\350\267\257\345\276\204", nullptr));
        btnSelectPretrained->setText(QCoreApplication::translate("TrainWidget", "\346\265\217\350\247\210", nullptr));
        groupParams->setTitle(QCoreApplication::translate("TrainWidget", "\350\266\205\345\217\202\346\225\260", nullptr));
        lbEpochs->setText(QCoreApplication::translate("TrainWidget", "epochs:", nullptr));
        lbBatch->setText(QCoreApplication::translate("TrainWidget", "batch:", nullptr));
        lbLR->setText(QCoreApplication::translate("TrainWidget", "\345\255\246\344\271\240\347\216\207:", nullptr));
        lbOptimizer->setText(QCoreApplication::translate("TrainWidget", "\344\274\230\345\214\226\345\231\250:", nullptr));
        lbImgsz->setText(QCoreApplication::translate("TrainWidget", "imgsz:", nullptr));
        lbDevice->setText(QCoreApplication::translate("TrainWidget", "device:", nullptr));
        lbWorkers->setText(QCoreApplication::translate("TrainWidget", "workers:", nullptr));
        groupOutput->setTitle(QCoreApplication::translate("TrainWidget", "\350\276\223\345\207\272", nullptr));
        lbProject->setText(QCoreApplication::translate("TrainWidget", "\344\277\235\345\255\230\347\233\256\345\275\225:", nullptr));
        btnSelectProject->setText(QCoreApplication::translate("TrainWidget", "\346\265\217\350\247\210", nullptr));
        groupCmd->setTitle(QCoreApplication::translate("TrainWidget", "\345\221\275\344\273\244\351\242\204\350\247\210", nullptr));
        btnStart->setText(QCoreApplication::translate("TrainWidget", "\345\274\200\345\247\213\350\256\255\347\273\203", nullptr));
        btnStop->setText(QCoreApplication::translate("TrainWidget", "\345\201\234\346\255\242", nullptr));
        lblCurrentLoss->setText(QCoreApplication::translate("TrainWidget", "\347\255\211\345\276\205\350\256\255\347\273\203...", nullptr));
        groupQuant->setTitle(QCoreApplication::translate("TrainWidget", "\346\250\241\345\236\213\351\207\217\345\214\226", nullptr));
        btnSelectQuantModel->setText(QCoreApplication::translate("TrainWidget", "\346\265\217\350\247\210", nullptr));
        lbFormat->setText(QCoreApplication::translate("TrainWidget", "\346\240\274\345\274\217:", nullptr));
        lbPrecision->setText(QCoreApplication::translate("TrainWidget", "\347\262\276\345\272\246:", nullptr));
        lbQuantDev->setText(QCoreApplication::translate("TrainWidget", "\350\256\276\345\244\207:", nullptr));
        btnQuantify->setText(QCoreApplication::translate("TrainWidget", "\345\274\200\345\247\213\351\207\217\345\214\226", nullptr));
        btnStopQuant->setText(QCoreApplication::translate("TrainWidget", "\345\201\234\346\255\242", nullptr));
        btnSaveRecord->setText(QCoreApplication::translate("TrainWidget", "\344\277\235\345\255\230\350\256\255\347\273\203\350\256\260\345\275\225\345\210\260\346\225\260\346\215\256\345\272\223", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(trainTab), QCoreApplication::translate("TrainWidget", "\350\256\255\347\273\203\346\227\245\345\277\227", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(quantTab), QCoreApplication::translate("TrainWidget", "\351\207\217\345\214\226\346\227\245\345\277\227", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableMetrics->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("TrainWidget", "\346\214\207\346\240\207", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableMetrics->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("TrainWidget", "\345\200\274", nullptr));
        lbModelPathLabel->setText(QCoreApplication::translate("TrainWidget", "\346\250\241\345\236\213\350\267\257\345\276\204:", nullptr));
        lblModelPath->setText(QCoreApplication::translate("TrainWidget", "-", nullptr));
        lbTrainTimeLabel->setText(QCoreApplication::translate("TrainWidget", "\350\256\255\347\273\203\350\200\227\346\227\266:", nullptr));
        lblTrainTime->setText(QCoreApplication::translate("TrainWidget", "-", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(metricsTab), QCoreApplication::translate("TrainWidget", "\346\200\247\350\203\275\346\214\207\346\240\207", nullptr));
        (void)TrainWidget;
    } // retranslateUi

};

namespace Ui {
    class TrainWidget: public Ui_TrainWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TRAINWIDGET_H
