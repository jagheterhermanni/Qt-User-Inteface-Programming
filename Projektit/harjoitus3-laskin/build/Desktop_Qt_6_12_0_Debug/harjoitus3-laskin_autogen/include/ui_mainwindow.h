/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QFrame *frame;
    QLineEdit *lineEdit;
    QPushButton *sevenBtn;
    QPushButton *eightBtn;
    QPushButton *nineBtn;
    QPushButton *divideBtn;
    QPushButton *multiplyBtn;
    QPushButton *sixBtn;
    QPushButton *fiveBtn;
    QPushButton *fourBtn;
    QPushButton *oneBtn;
    QPushButton *twoBtn;
    QPushButton *threeBtn;
    QPushButton *subtractionBtn;
    QPushButton *additionBtn;
    QPushButton *equalsBtn;
    QPushButton *decimalPointBtn;
    QPushButton *zeroBtn;
    QPushButton *backSpace;
    QPushButton *clearBtn;
    QToolButton *toolButton;
    QMenuBar *menubar;
    QMenu *menuLaskin;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(252, 406);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        frame = new QFrame(centralwidget);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(10, 50, 231, 311));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        lineEdit = new QLineEdit(frame);
        lineEdit->setObjectName("lineEdit");
        lineEdit->setGeometry(QRect(10, 10, 211, 41));
        lineEdit->setAlignment(Qt::AlignmentFlag::AlignRight|Qt::AlignmentFlag::AlignVCenter);
        lineEdit->setReadOnly(true);
        sevenBtn = new QPushButton(frame);
        sevenBtn->setObjectName("sevenBtn");
        sevenBtn->setGeometry(QRect(20, 110, 41, 41));
        eightBtn = new QPushButton(frame);
        eightBtn->setObjectName("eightBtn");
        eightBtn->setGeometry(QRect(70, 110, 41, 41));
        nineBtn = new QPushButton(frame);
        nineBtn->setObjectName("nineBtn");
        nineBtn->setGeometry(QRect(120, 110, 41, 41));
        divideBtn = new QPushButton(frame);
        divideBtn->setObjectName("divideBtn");
        divideBtn->setGeometry(QRect(170, 110, 41, 41));
        multiplyBtn = new QPushButton(frame);
        multiplyBtn->setObjectName("multiplyBtn");
        multiplyBtn->setGeometry(QRect(170, 160, 41, 41));
        sixBtn = new QPushButton(frame);
        sixBtn->setObjectName("sixBtn");
        sixBtn->setGeometry(QRect(120, 160, 41, 41));
        fiveBtn = new QPushButton(frame);
        fiveBtn->setObjectName("fiveBtn");
        fiveBtn->setGeometry(QRect(70, 160, 41, 41));
        fourBtn = new QPushButton(frame);
        fourBtn->setObjectName("fourBtn");
        fourBtn->setGeometry(QRect(20, 160, 41, 41));
        oneBtn = new QPushButton(frame);
        oneBtn->setObjectName("oneBtn");
        oneBtn->setGeometry(QRect(20, 210, 41, 41));
        twoBtn = new QPushButton(frame);
        twoBtn->setObjectName("twoBtn");
        twoBtn->setGeometry(QRect(70, 210, 41, 41));
        threeBtn = new QPushButton(frame);
        threeBtn->setObjectName("threeBtn");
        threeBtn->setGeometry(QRect(120, 210, 41, 41));
        subtractionBtn = new QPushButton(frame);
        subtractionBtn->setObjectName("subtractionBtn");
        subtractionBtn->setGeometry(QRect(170, 210, 41, 41));
        additionBtn = new QPushButton(frame);
        additionBtn->setObjectName("additionBtn");
        additionBtn->setGeometry(QRect(170, 260, 41, 41));
        equalsBtn = new QPushButton(frame);
        equalsBtn->setObjectName("equalsBtn");
        equalsBtn->setGeometry(QRect(120, 260, 41, 41));
        decimalPointBtn = new QPushButton(frame);
        decimalPointBtn->setObjectName("decimalPointBtn");
        decimalPointBtn->setGeometry(QRect(70, 260, 41, 41));
        zeroBtn = new QPushButton(frame);
        zeroBtn->setObjectName("zeroBtn");
        zeroBtn->setGeometry(QRect(20, 260, 41, 41));
        backSpace = new QPushButton(frame);
        backSpace->setObjectName("backSpace");
        backSpace->setGeometry(QRect(20, 60, 91, 41));
        clearBtn = new QPushButton(frame);
        clearBtn->setObjectName("clearBtn");
        clearBtn->setGeometry(QRect(120, 60, 91, 41));
        toolButton = new QToolButton(centralwidget);
        toolButton->setObjectName("toolButton");
        toolButton->setGeometry(QRect(10, 10, 41, 31));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menuLaskin = new QMenu(menubar);
        menuLaskin->setObjectName("menuLaskin");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuLaskin->menuAction());

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        sevenBtn->setText(QCoreApplication::translate("MainWindow", "7", nullptr));
        eightBtn->setText(QCoreApplication::translate("MainWindow", "8", nullptr));
        nineBtn->setText(QCoreApplication::translate("MainWindow", "9", nullptr));
        divideBtn->setText(QCoreApplication::translate("MainWindow", "/", nullptr));
        multiplyBtn->setText(QCoreApplication::translate("MainWindow", "x", nullptr));
        sixBtn->setText(QCoreApplication::translate("MainWindow", "6", nullptr));
        fiveBtn->setText(QCoreApplication::translate("MainWindow", "5", nullptr));
        fourBtn->setText(QCoreApplication::translate("MainWindow", "4", nullptr));
        oneBtn->setText(QCoreApplication::translate("MainWindow", "1", nullptr));
        twoBtn->setText(QCoreApplication::translate("MainWindow", "2", nullptr));
        threeBtn->setText(QCoreApplication::translate("MainWindow", "3", nullptr));
        subtractionBtn->setText(QCoreApplication::translate("MainWindow", "-", nullptr));
        additionBtn->setText(QCoreApplication::translate("MainWindow", "+", nullptr));
        equalsBtn->setText(QCoreApplication::translate("MainWindow", "=", nullptr));
        decimalPointBtn->setText(QCoreApplication::translate("MainWindow", ".", nullptr));
        zeroBtn->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        backSpace->setText(QCoreApplication::translate("MainWindow", "Backspace", nullptr));
        clearBtn->setText(QCoreApplication::translate("MainWindow", "Clear", nullptr));
        toolButton->setText(QCoreApplication::translate("MainWindow", "Info", nullptr));
        menuLaskin->setTitle(QCoreApplication::translate("MainWindow", "Laskin", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
