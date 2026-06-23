/********************************************************************************
** Form generated from reading UI file 'detectwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DETECTWIDGET_H
#define UI_DETECTWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DetectWidget
{
public:
    QHBoxLayout *mainHLayout;
    QScrollArea *scrollLeft;
    QWidget *leftPanel;
    QVBoxLayout *leftLayout;
    QGroupBox *groupPythonModel;
    QHBoxLayout *hboxLayout;
    QLineEdit *txtPythonModel;
    QPushButton *btnSelectPythonModel;
    QGroupBox *groupCppModel;
    QHBoxLayout *hboxLayout1;
    QLineEdit *txtCppModel;
    QPushButton *btnSelectCppModel;
    QGroupBox *groupInput;
    QVBoxLayout *vboxLayout;
    QLineEdit *txtImagePath;
    QPushButton *btnSelectImage;
    QGroupBox *groupParams;
    QVBoxLayout *vboxLayout1;
    QHBoxLayout *hboxLayout2;
    QLabel *lbConf;
    QSlider *sliderConf;
    QLabel *lblConfValue;
    QHBoxLayout *hboxLayout3;
    QLabel *lbIoU;
    QSlider *sliderIoU;
    QLabel *lblIoUValue;
    QHBoxLayout *hboxLayout4;
    QPushButton *btnPythonInfer;
    QPushButton *btnCppInfer;
    QHBoxLayout *hboxLayout5;
    QLabel *lblPythonTime;
    QLabel *lblCppTime;
    QLabel *lbResults;
    QTableWidget *tableResults;
    QTextEdit *txtLog;
    QHBoxLayout *hboxLayout6;
    QPushButton *btnSaveResult;
    QPushButton *btnSaveRecord;
    QLabel *lblStatus;
    QSpacerItem *vSpacer;
    QLabel *lblImage;

    void setupUi(QWidget *DetectWidget)
    {
        if (DetectWidget->objectName().isEmpty())
            DetectWidget->setObjectName("DetectWidget");
        DetectWidget->resize(1300, 720);
        mainHLayout = new QHBoxLayout(DetectWidget);
        mainHLayout->setObjectName("mainHLayout");
        scrollLeft = new QScrollArea(DetectWidget);
        scrollLeft->setObjectName("scrollLeft");
        scrollLeft->setMinimumSize(QSize(320, 0));
        scrollLeft->setMaximumSize(QSize(350, 16777215));
        scrollLeft->setWidgetResizable(true);
        leftPanel = new QWidget();
        leftPanel->setObjectName("leftPanel");
        leftLayout = new QVBoxLayout(leftPanel);
        leftLayout->setObjectName("leftLayout");
        groupPythonModel = new QGroupBox(leftPanel);
        groupPythonModel->setObjectName("groupPythonModel");
        hboxLayout = new QHBoxLayout(groupPythonModel);
        hboxLayout->setObjectName("hboxLayout");
        txtPythonModel = new QLineEdit(groupPythonModel);
        txtPythonModel->setObjectName("txtPythonModel");

        hboxLayout->addWidget(txtPythonModel);

        btnSelectPythonModel = new QPushButton(groupPythonModel);
        btnSelectPythonModel->setObjectName("btnSelectPythonModel");

        hboxLayout->addWidget(btnSelectPythonModel);


        leftLayout->addWidget(groupPythonModel);

        groupCppModel = new QGroupBox(leftPanel);
        groupCppModel->setObjectName("groupCppModel");
        hboxLayout1 = new QHBoxLayout(groupCppModel);
        hboxLayout1->setObjectName("hboxLayout1");
        txtCppModel = new QLineEdit(groupCppModel);
        txtCppModel->setObjectName("txtCppModel");

        hboxLayout1->addWidget(txtCppModel);

        btnSelectCppModel = new QPushButton(groupCppModel);
        btnSelectCppModel->setObjectName("btnSelectCppModel");

        hboxLayout1->addWidget(btnSelectCppModel);


        leftLayout->addWidget(groupCppModel);

        groupInput = new QGroupBox(leftPanel);
        groupInput->setObjectName("groupInput");
        vboxLayout = new QVBoxLayout(groupInput);
        vboxLayout->setObjectName("vboxLayout");
        txtImagePath = new QLineEdit(groupInput);
        txtImagePath->setObjectName("txtImagePath");
        txtImagePath->setReadOnly(true);

        vboxLayout->addWidget(txtImagePath);

        btnSelectImage = new QPushButton(groupInput);
        btnSelectImage->setObjectName("btnSelectImage");

        vboxLayout->addWidget(btnSelectImage);


        leftLayout->addWidget(groupInput);

        groupParams = new QGroupBox(leftPanel);
        groupParams->setObjectName("groupParams");
        vboxLayout1 = new QVBoxLayout(groupParams);
        vboxLayout1->setObjectName("vboxLayout1");
        hboxLayout2 = new QHBoxLayout();
        hboxLayout2->setObjectName("hboxLayout2");
        lbConf = new QLabel(groupParams);
        lbConf->setObjectName("lbConf");

        hboxLayout2->addWidget(lbConf);

        sliderConf = new QSlider(groupParams);
        sliderConf->setObjectName("sliderConf");
        sliderConf->setOrientation(Qt::Horizontal);

        hboxLayout2->addWidget(sliderConf);

        lblConfValue = new QLabel(groupParams);
        lblConfValue->setObjectName("lblConfValue");
        lblConfValue->setMinimumSize(QSize(40, 0));

        hboxLayout2->addWidget(lblConfValue);


        vboxLayout1->addLayout(hboxLayout2);

        hboxLayout3 = new QHBoxLayout();
        hboxLayout3->setObjectName("hboxLayout3");
        lbIoU = new QLabel(groupParams);
        lbIoU->setObjectName("lbIoU");

        hboxLayout3->addWidget(lbIoU);

        sliderIoU = new QSlider(groupParams);
        sliderIoU->setObjectName("sliderIoU");
        sliderIoU->setOrientation(Qt::Horizontal);

        hboxLayout3->addWidget(sliderIoU);

        lblIoUValue = new QLabel(groupParams);
        lblIoUValue->setObjectName("lblIoUValue");
        lblIoUValue->setMinimumSize(QSize(40, 0));

        hboxLayout3->addWidget(lblIoUValue);


        vboxLayout1->addLayout(hboxLayout3);


        leftLayout->addWidget(groupParams);

        hboxLayout4 = new QHBoxLayout();
        hboxLayout4->setObjectName("hboxLayout4");
        btnPythonInfer = new QPushButton(leftPanel);
        btnPythonInfer->setObjectName("btnPythonInfer");
        btnPythonInfer->setMinimumHeight(45);

        hboxLayout4->addWidget(btnPythonInfer);

        btnCppInfer = new QPushButton(leftPanel);
        btnCppInfer->setObjectName("btnCppInfer");
        btnCppInfer->setMinimumHeight(45);

        hboxLayout4->addWidget(btnCppInfer);


        leftLayout->addLayout(hboxLayout4);

        hboxLayout5 = new QHBoxLayout();
        hboxLayout5->setObjectName("hboxLayout5");
        lblPythonTime = new QLabel(leftPanel);
        lblPythonTime->setObjectName("lblPythonTime");

        hboxLayout5->addWidget(lblPythonTime);

        lblCppTime = new QLabel(leftPanel);
        lblCppTime->setObjectName("lblCppTime");

        hboxLayout5->addWidget(lblCppTime);


        leftLayout->addLayout(hboxLayout5);

        lbResults = new QLabel(leftPanel);
        lbResults->setObjectName("lbResults");

        leftLayout->addWidget(lbResults);

        tableResults = new QTableWidget(leftPanel);
        if (tableResults->columnCount() < 5)
            tableResults->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableResults->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableResults->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableResults->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableResults->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableResults->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        tableResults->setObjectName("tableResults");
        tableResults->setMinimumHeight(120);
        tableResults->setColumnCount(5);
        tableResults->horizontalHeader()->setVisible(true);

        leftLayout->addWidget(tableResults);

        txtLog = new QTextEdit(leftPanel);
        txtLog->setObjectName("txtLog");
        txtLog->setMaximumHeight(100);
        txtLog->setReadOnly(true);

        leftLayout->addWidget(txtLog);

        hboxLayout6 = new QHBoxLayout();
        hboxLayout6->setObjectName("hboxLayout6");
        btnSaveResult = new QPushButton(leftPanel);
        btnSaveResult->setObjectName("btnSaveResult");

        hboxLayout6->addWidget(btnSaveResult);

        btnSaveRecord = new QPushButton(leftPanel);
        btnSaveRecord->setObjectName("btnSaveRecord");

        hboxLayout6->addWidget(btnSaveRecord);


        leftLayout->addLayout(hboxLayout6);

        lblStatus = new QLabel(leftPanel);
        lblStatus->setObjectName("lblStatus");

        leftLayout->addWidget(lblStatus);

        vSpacer = new QSpacerItem(0, 0, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        leftLayout->addItem(vSpacer);

        scrollLeft->setWidget(leftPanel);

        mainHLayout->addWidget(scrollLeft);

        lblImage = new QLabel(DetectWidget);
        lblImage->setObjectName("lblImage");
        lblImage->setMinimumSize(QSize(640, 480));
        lblImage->setAlignment(Qt::AlignCenter);

        mainHLayout->addWidget(lblImage);


        retranslateUi(DetectWidget);

        QMetaObject::connectSlotsByName(DetectWidget);
    } // setupUi

    void retranslateUi(QWidget *DetectWidget)
    {
        groupPythonModel->setTitle(QCoreApplication::translate("DetectWidget", "Python \346\250\241\345\236\213 (.pt)", nullptr));
        btnSelectPythonModel->setText(QCoreApplication::translate("DetectWidget", "\346\265\217\350\247\210", nullptr));
        groupCppModel->setTitle(QCoreApplication::translate("DetectWidget", "C++ \346\250\241\345\236\213 (.onnx)", nullptr));
        btnSelectCppModel->setText(QCoreApplication::translate("DetectWidget", "\346\265\217\350\247\210", nullptr));
        groupInput->setTitle(QCoreApplication::translate("DetectWidget", "\345\233\276\345\203\217\350\276\223\345\205\245", nullptr));
        btnSelectImage->setText(QCoreApplication::translate("DetectWidget", "\351\200\211\346\213\251\345\233\276\345\203\217", nullptr));
        groupParams->setTitle(QCoreApplication::translate("DetectWidget", "\346\216\250\347\220\206\345\217\202\346\225\260", nullptr));
        lbConf->setText(QCoreApplication::translate("DetectWidget", "\347\275\256\344\277\241\345\272\246:", nullptr));
        lblConfValue->setText(QCoreApplication::translate("DetectWidget", "0.25", nullptr));
        lbIoU->setText(QCoreApplication::translate("DetectWidget", "IoU:", nullptr));
        lblIoUValue->setText(QCoreApplication::translate("DetectWidget", "0.45", nullptr));
        btnPythonInfer->setText(QCoreApplication::translate("DetectWidget", "Python \346\216\250\347\220\206", nullptr));
        btnCppInfer->setText(QCoreApplication::translate("DetectWidget", "C++ \346\216\250\347\220\206", nullptr));
        lblPythonTime->setText(QCoreApplication::translate("DetectWidget", "Python: -", nullptr));
        lblPythonTime->setStyleSheet(QCoreApplication::translate("DetectWidget", "color:#FF5050;font-weight:bold;", nullptr));
        lblCppTime->setText(QCoreApplication::translate("DetectWidget", "C++: -", nullptr));
        lblCppTime->setStyleSheet(QCoreApplication::translate("DetectWidget", "color:#5050FF;font-weight:bold;", nullptr));
        lbResults->setText(QCoreApplication::translate("DetectWidget", "\346\243\200\346\265\213\347\273\223\346\236\234", nullptr));
        lbResults->setStyleSheet(QCoreApplication::translate("DetectWidget", "font-weight:bold;", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableResults->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("DetectWidget", "#", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableResults->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("DetectWidget", "\347\261\273\345\210\253", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableResults->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("DetectWidget", "\347\275\256\344\277\241\345\272\246", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableResults->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("DetectWidget", "\345\235\220\346\240\207", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableResults->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("DetectWidget", "\346\250\241\345\274\217", nullptr));
        btnSaveResult->setText(QCoreApplication::translate("DetectWidget", "\344\277\235\345\255\230\347\273\223\346\236\234\345\233\276", nullptr));
        btnSaveRecord->setText(QCoreApplication::translate("DetectWidget", "\344\277\235\345\255\230\345\210\260\346\225\260\346\215\256\345\272\223", nullptr));
        lblStatus->setText(QCoreApplication::translate("DetectWidget", "\345\260\261\347\273\252", nullptr));
        lblImage->setText(QCoreApplication::translate("DetectWidget", "\351\200\211\346\213\251\345\233\276\345\203\217\345\274\200\345\247\213\346\243\200\346\265\213", nullptr));
        lblImage->setStyleSheet(QCoreApplication::translate("DetectWidget", "background-color: #2d2d2d; color: white; border: 2px solid #555;", nullptr));
        (void)DetectWidget;
    } // retranslateUi

};

namespace Ui {
    class DetectWidget: public Ui_DetectWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DETECTWIDGET_H
