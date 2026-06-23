/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *mainVLayout;
    QHBoxLayout *navButtonLayout;
    QPushButton *btnDetect;
    QPushButton *btnAnnotate;
    QPushButton *btnTrain;
    QStackedWidget *stackedWidget;
    QMenuBar *menubar;
    QToolBar *toolbar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1400, 850);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        mainVLayout = new QVBoxLayout(centralwidget);
        mainVLayout->setObjectName("mainVLayout");
        navButtonLayout = new QHBoxLayout();
        navButtonLayout->setObjectName("navButtonLayout");
        btnDetect = new QPushButton(centralwidget);
        btnDetect->setObjectName("btnDetect");
        btnDetect->setMinimumHeight(50);

        navButtonLayout->addWidget(btnDetect);

        btnAnnotate = new QPushButton(centralwidget);
        btnAnnotate->setObjectName("btnAnnotate");
        btnAnnotate->setMinimumHeight(50);

        navButtonLayout->addWidget(btnAnnotate);

        btnTrain = new QPushButton(centralwidget);
        btnTrain->setObjectName("btnTrain");
        btnTrain->setMinimumHeight(50);

        navButtonLayout->addWidget(btnTrain);


        mainVLayout->addLayout(navButtonLayout);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");

        mainVLayout->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1400, 21));
        MainWindow->setMenuBar(menubar);
        toolbar = new QToolBar(MainWindow);
        toolbar->setObjectName("toolbar");
        MainWindow->addToolBar(Qt::ToolBarArea::TopToolBarArea, toolbar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\345\256\211\345\205\250\345\270\275\346\243\200\346\265\213\346\240\207\346\263\250\347\263\273\347\273\237", nullptr));
        btnDetect->setText(QCoreApplication::translate("MainWindow", "\346\250\241\345\236\213\346\216\250\347\220\206", nullptr));
        btnAnnotate->setText(QCoreApplication::translate("MainWindow", "\346\225\260\346\215\256\346\240\207\346\263\250", nullptr));
        btnTrain->setText(QCoreApplication::translate("MainWindow", "\346\250\241\345\236\213\350\256\255\347\273\203", nullptr));
        toolbar->setWindowTitle(QCoreApplication::translate("MainWindow", "\344\270\273\345\267\245\345\205\267\346\240\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
