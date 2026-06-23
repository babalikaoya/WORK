/********************************************************************************
** Form generated from reading UI file 'annotatewidget.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ANNOTATEWIDGET_H
#define UI_ANNOTATEWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AnnotateWidget
{
public:
    QHBoxLayout *mainLayout;
    QScrollArea *scrollLeft;
    QWidget *leftPanel;
    QVBoxLayout *leftLayout;
    QLabel *labelDataset;
    QComboBox *comboDataset;
    QHBoxLayout *dsBtnLayout;
    QPushButton *btnNewDataset;
    QPushButton *btnDeleteDataset;
    QPushButton *btnImportImages;
    QLabel *labelImages;
    QListWidget *listImages;
    QHBoxLayout *navBtnLayout;
    QPushButton *btnPrev;
    QPushButton *btnNext;
    QLabel *labelClass;
    QComboBox *comboClass;
    QHBoxLayout *classBtnLayout;
    QPushButton *btnAddClass;
    QPushButton *btnDeleteClass;
    QLabel *labelMode;
    QHBoxLayout *modeBtnLayout;
    QPushButton *btnDrawMode;
    QPushButton *btnEditMode;
    QPushButton *btnBrowseMode;
    QHBoxLayout *opBtnLayout;
    QPushButton *btnUndo;
    QPushButton *btnRedo;
    QPushButton *btnDeleteBox;
    QPushButton *btnSave;
    QPushButton *btnExportYOLO;
    QLabel *labelAnns;
    QTableWidget *tableAnnotations;
    QLabel *lblFilename;
    QLabel *lblCoords;
    QLabel *lblStatus;
    QSpacerItem *vSpacer;
    QGraphicsView *graphicsView;

    void setupUi(QWidget *AnnotateWidget)
    {
        if (AnnotateWidget->objectName().isEmpty())
            AnnotateWidget->setObjectName("AnnotateWidget");
        AnnotateWidget->resize(1300, 720);
        mainLayout = new QHBoxLayout(AnnotateWidget);
        mainLayout->setObjectName("mainLayout");
        scrollLeft = new QScrollArea(AnnotateWidget);
        scrollLeft->setObjectName("scrollLeft");
        scrollLeft->setMinimumSize(QSize(280, 0));
        scrollLeft->setMaximumSize(QSize(300, 16777215));
        scrollLeft->setWidgetResizable(true);
        leftPanel = new QWidget();
        leftPanel->setObjectName("leftPanel");
        leftLayout = new QVBoxLayout(leftPanel);
        leftLayout->setObjectName("leftLayout");
        labelDataset = new QLabel(leftPanel);
        labelDataset->setObjectName("labelDataset");

        leftLayout->addWidget(labelDataset);

        comboDataset = new QComboBox(leftPanel);
        comboDataset->setObjectName("comboDataset");

        leftLayout->addWidget(comboDataset);

        dsBtnLayout = new QHBoxLayout();
        dsBtnLayout->setObjectName("dsBtnLayout");
        btnNewDataset = new QPushButton(leftPanel);
        btnNewDataset->setObjectName("btnNewDataset");

        dsBtnLayout->addWidget(btnNewDataset);

        btnDeleteDataset = new QPushButton(leftPanel);
        btnDeleteDataset->setObjectName("btnDeleteDataset");

        dsBtnLayout->addWidget(btnDeleteDataset);

        btnImportImages = new QPushButton(leftPanel);
        btnImportImages->setObjectName("btnImportImages");

        dsBtnLayout->addWidget(btnImportImages);


        leftLayout->addLayout(dsBtnLayout);

        labelImages = new QLabel(leftPanel);
        labelImages->setObjectName("labelImages");

        leftLayout->addWidget(labelImages);

        listImages = new QListWidget(leftPanel);
        listImages->setObjectName("listImages");
        listImages->setMinimumHeight(120);
        listImages->setMaximumHeight(200);

        leftLayout->addWidget(listImages);

        navBtnLayout = new QHBoxLayout();
        navBtnLayout->setObjectName("navBtnLayout");
        btnPrev = new QPushButton(leftPanel);
        btnPrev->setObjectName("btnPrev");

        navBtnLayout->addWidget(btnPrev);

        btnNext = new QPushButton(leftPanel);
        btnNext->setObjectName("btnNext");

        navBtnLayout->addWidget(btnNext);


        leftLayout->addLayout(navBtnLayout);

        labelClass = new QLabel(leftPanel);
        labelClass->setObjectName("labelClass");

        leftLayout->addWidget(labelClass);

        comboClass = new QComboBox(leftPanel);
        comboClass->setObjectName("comboClass");

        leftLayout->addWidget(comboClass);

        classBtnLayout = new QHBoxLayout();
        classBtnLayout->setObjectName("classBtnLayout");
        btnAddClass = new QPushButton(leftPanel);
        btnAddClass->setObjectName("btnAddClass");

        classBtnLayout->addWidget(btnAddClass);

        btnDeleteClass = new QPushButton(leftPanel);
        btnDeleteClass->setObjectName("btnDeleteClass");

        classBtnLayout->addWidget(btnDeleteClass);


        leftLayout->addLayout(classBtnLayout);

        labelMode = new QLabel(leftPanel);
        labelMode->setObjectName("labelMode");

        leftLayout->addWidget(labelMode);

        modeBtnLayout = new QHBoxLayout();
        modeBtnLayout->setObjectName("modeBtnLayout");
        btnDrawMode = new QPushButton(leftPanel);
        btnDrawMode->setObjectName("btnDrawMode");

        modeBtnLayout->addWidget(btnDrawMode);

        btnEditMode = new QPushButton(leftPanel);
        btnEditMode->setObjectName("btnEditMode");

        modeBtnLayout->addWidget(btnEditMode);

        btnBrowseMode = new QPushButton(leftPanel);
        btnBrowseMode->setObjectName("btnBrowseMode");

        modeBtnLayout->addWidget(btnBrowseMode);


        leftLayout->addLayout(modeBtnLayout);

        opBtnLayout = new QHBoxLayout();
        opBtnLayout->setObjectName("opBtnLayout");
        btnUndo = new QPushButton(leftPanel);
        btnUndo->setObjectName("btnUndo");
        btnUndo->setEnabled(false);

        opBtnLayout->addWidget(btnUndo);

        btnRedo = new QPushButton(leftPanel);
        btnRedo->setObjectName("btnRedo");
        btnRedo->setEnabled(false);

        opBtnLayout->addWidget(btnRedo);

        btnDeleteBox = new QPushButton(leftPanel);
        btnDeleteBox->setObjectName("btnDeleteBox");

        opBtnLayout->addWidget(btnDeleteBox);


        leftLayout->addLayout(opBtnLayout);

        btnSave = new QPushButton(leftPanel);
        btnSave->setObjectName("btnSave");

        leftLayout->addWidget(btnSave);

        btnExportYOLO = new QPushButton(leftPanel);
        btnExportYOLO->setObjectName("btnExportYOLO");

        leftLayout->addWidget(btnExportYOLO);

        labelAnns = new QLabel(leftPanel);
        labelAnns->setObjectName("labelAnns");

        leftLayout->addWidget(labelAnns);

        tableAnnotations = new QTableWidget(leftPanel);
        if (tableAnnotations->columnCount() < 3)
            tableAnnotations->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableAnnotations->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableAnnotations->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableAnnotations->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        tableAnnotations->setObjectName("tableAnnotations");
        tableAnnotations->setMinimumHeight(100);
        tableAnnotations->setColumnCount(3);
        tableAnnotations->horizontalHeader()->setVisible(true);

        leftLayout->addWidget(tableAnnotations);

        lblFilename = new QLabel(leftPanel);
        lblFilename->setObjectName("lblFilename");

        leftLayout->addWidget(lblFilename);

        lblCoords = new QLabel(leftPanel);
        lblCoords->setObjectName("lblCoords");

        leftLayout->addWidget(lblCoords);

        lblStatus = new QLabel(leftPanel);
        lblStatus->setObjectName("lblStatus");

        leftLayout->addWidget(lblStatus);

        vSpacer = new QSpacerItem(0, 0, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        leftLayout->addItem(vSpacer);

        scrollLeft->setWidget(leftPanel);

        mainLayout->addWidget(scrollLeft);

        graphicsView = new QGraphicsView(AnnotateWidget);
        graphicsView->setObjectName("graphicsView");

        mainLayout->addWidget(graphicsView);


        retranslateUi(AnnotateWidget);

        QMetaObject::connectSlotsByName(AnnotateWidget);
    } // setupUi

    void retranslateUi(QWidget *AnnotateWidget)
    {
        labelDataset->setText(QCoreApplication::translate("AnnotateWidget", "\346\225\260\346\215\256\351\233\206\347\256\241\347\220\206", nullptr));
        labelDataset->setStyleSheet(QCoreApplication::translate("AnnotateWidget", "font-weight:bold;font-size:13px;", nullptr));
        btnNewDataset->setText(QCoreApplication::translate("AnnotateWidget", "\346\226\260\345\273\272", nullptr));
        btnDeleteDataset->setText(QCoreApplication::translate("AnnotateWidget", "\345\210\240\351\231\244", nullptr));
        btnImportImages->setText(QCoreApplication::translate("AnnotateWidget", "\345\257\274\345\205\245\345\233\276\345\203\217", nullptr));
        labelImages->setText(QCoreApplication::translate("AnnotateWidget", "\345\233\276\345\203\217\345\210\227\350\241\250", nullptr));
        labelImages->setStyleSheet(QCoreApplication::translate("AnnotateWidget", "font-weight:bold;font-size:13px;", nullptr));
        btnPrev->setText(QCoreApplication::translate("AnnotateWidget", "\344\270\212\344\270\200\345\274\240", nullptr));
        btnNext->setText(QCoreApplication::translate("AnnotateWidget", "\344\270\213\344\270\200\345\274\240", nullptr));
        labelClass->setText(QCoreApplication::translate("AnnotateWidget", "\347\261\273\345\210\253\351\200\211\346\213\251", nullptr));
        labelClass->setStyleSheet(QCoreApplication::translate("AnnotateWidget", "font-weight:bold;font-size:13px;", nullptr));
        btnAddClass->setText(QCoreApplication::translate("AnnotateWidget", "\346\267\273\345\212\240", nullptr));
        btnDeleteClass->setText(QCoreApplication::translate("AnnotateWidget", "\345\210\240\351\231\244", nullptr));
        labelMode->setText(QCoreApplication::translate("AnnotateWidget", "\346\240\207\346\263\250\346\250\241\345\274\217", nullptr));
        labelMode->setStyleSheet(QCoreApplication::translate("AnnotateWidget", "font-weight:bold;font-size:13px;", nullptr));
        btnDrawMode->setText(QCoreApplication::translate("AnnotateWidget", "\347\273\230\345\210\266", nullptr));
        btnEditMode->setText(QCoreApplication::translate("AnnotateWidget", "\347\274\226\350\276\221", nullptr));
        btnBrowseMode->setText(QCoreApplication::translate("AnnotateWidget", "\346\265\217\350\247\210", nullptr));
        btnUndo->setText(QCoreApplication::translate("AnnotateWidget", "\346\222\244\351\224\200", nullptr));
        btnRedo->setText(QCoreApplication::translate("AnnotateWidget", "\351\207\215\345\201\232", nullptr));
        btnDeleteBox->setText(QCoreApplication::translate("AnnotateWidget", "\345\210\240\351\231\244\346\241\206", nullptr));
        btnSave->setText(QCoreApplication::translate("AnnotateWidget", "\344\277\235\345\255\230", nullptr));
        btnExportYOLO->setText(QCoreApplication::translate("AnnotateWidget", "\345\257\274\345\207\272YOLO\346\225\260\346\215\256\351\233\206", nullptr));
        labelAnns->setText(QCoreApplication::translate("AnnotateWidget", "\346\240\207\346\263\250\346\241\206\345\210\227\350\241\250", nullptr));
        labelAnns->setStyleSheet(QCoreApplication::translate("AnnotateWidget", "font-weight:bold;font-size:13px;", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableAnnotations->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("AnnotateWidget", "#", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableAnnotations->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("AnnotateWidget", "\347\261\273\345\210\253", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableAnnotations->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("AnnotateWidget", "\345\235\220\346\240\207", nullptr));
        lblFilename->setText(QCoreApplication::translate("AnnotateWidget", "\346\234\252\346\211\223\345\274\200", nullptr));
        lblCoords->setText(QCoreApplication::translate("AnnotateWidget", "\345\235\220\346\240\207: (0, 0) | \347\274\251\346\224\276: 100%", nullptr));
        lblStatus->setText(QCoreApplication::translate("AnnotateWidget", "\345\260\261\347\273\252", nullptr));
        (void)AnnotateWidget;
    } // retranslateUi

};

namespace Ui {
    class AnnotateWidget: public Ui_AnnotateWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ANNOTATEWIDGET_H
