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
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCalendarWidget>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QCommandLinkButton>
#include <QtWidgets/QDial>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLCDNumber>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTabWidget *tabWidget;
    QWidget *tab_1;
    QWidget *horizontalLayoutWidget;
    QHBoxLayout *horizontalLayout;
    QLabel *volumeLabel;
    QCheckBox *volumeOnOff;
    QWidget *horizontalLayoutWidget_2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *defaultDeviceLabel;
    QRadioButton *headphones;
    QRadioButton *speakers;
    QSlider *outputVolumeSlider;
    QWidget *horizontalLayoutWidget_5;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label;
    QLabel *volumeInt;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QProgressBar *progressBar;
    QWidget *tab_2;
    QCalendarWidget *calendarWidget;
    QDial *dial;
    QLabel *dateInt;
    QLabel *label_7;
    QLCDNumber *lcdNumber;
    QLabel *label_9;
    QWidget *tab_3;
    QListWidget *listWidget;
    QCommandLinkButton *addList;
    QLineEdit *listEdit;
    QCommandLinkButton *rmList;
    QLabel *label_8;
    QTextEdit *textEdit;
    QLabel *label_6;
    QPushButton *pushButton;
    QLabel *label_5;
    QMenuBar *menubar;
    QMenu *menuHallintapaneeli;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(591, 525);
        MainWindow->setStyleSheet(QString::fromUtf8("background-color: rgb(222, 221, 218);\n"
""));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setGeometry(QRect(0, 0, 351, 501));
        tabWidget->setStyleSheet(QString::fromUtf8("background-color: rgb(222, 221, 218);\n"
"font: 500 10pt \"URW Gothic\";\n"
"color: rgb(0, 0, 0);"));
        tab_1 = new QWidget();
        tab_1->setObjectName("tab_1");
        horizontalLayoutWidget = new QWidget(tab_1);
        horizontalLayoutWidget->setObjectName("horizontalLayoutWidget");
        horizontalLayoutWidget->setGeometry(QRect(10, 90, 161, 31));
        horizontalLayout = new QHBoxLayout(horizontalLayoutWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        volumeLabel = new QLabel(horizontalLayoutWidget);
        volumeLabel->setObjectName("volumeLabel");

        horizontalLayout->addWidget(volumeLabel);

        volumeOnOff = new QCheckBox(horizontalLayoutWidget);
        volumeOnOff->setObjectName("volumeOnOff");
        volumeOnOff->setEnabled(true);
        volumeOnOff->setStyleSheet(QString::fromUtf8("font: 600 10pt \"URW Bookman\";\n"
"color: rgb(0, 0, 0);"));

        horizontalLayout->addWidget(volumeOnOff);

        horizontalLayoutWidget_2 = new QWidget(tab_1);
        horizontalLayoutWidget_2->setObjectName("horizontalLayoutWidget_2");
        horizontalLayoutWidget_2->setGeometry(QRect(10, 200, 271, 31));
        horizontalLayout_2 = new QHBoxLayout(horizontalLayoutWidget_2);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        defaultDeviceLabel = new QLabel(horizontalLayoutWidget_2);
        defaultDeviceLabel->setObjectName("defaultDeviceLabel");

        horizontalLayout_2->addWidget(defaultDeviceLabel);

        headphones = new QRadioButton(horizontalLayoutWidget_2);
        headphones->setObjectName("headphones");
        headphones->setStyleSheet(QString::fromUtf8("font: 600 10pt \"URW Bookman\";\n"
"color: rgb(0, 0, 0);"));

        horizontalLayout_2->addWidget(headphones);

        speakers = new QRadioButton(horizontalLayoutWidget_2);
        speakers->setObjectName("speakers");
        speakers->setStyleSheet(QString::fromUtf8("font: 600 10pt \"URW Bookman\";\n"
"color: rgb(0, 0, 0);"));
        speakers->setChecked(true);

        horizontalLayout_2->addWidget(speakers);

        outputVolumeSlider = new QSlider(tab_1);
        outputVolumeSlider->setObjectName("outputVolumeSlider");
        outputVolumeSlider->setGeometry(QRect(20, 280, 191, 20));
        outputVolumeSlider->setStyleSheet(QString::fromUtf8(""));
        outputVolumeSlider->setMaximum(100);
        outputVolumeSlider->setOrientation(Qt::Orientation::Horizontal);
        horizontalLayoutWidget_5 = new QWidget(tab_1);
        horizontalLayoutWidget_5->setObjectName("horizontalLayoutWidget_5");
        horizontalLayoutWidget_5->setGeometry(QRect(30, 260, 160, 21));
        horizontalLayout_5 = new QHBoxLayout(horizontalLayoutWidget_5);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(horizontalLayoutWidget_5);
        label->setObjectName("label");
        label->setStyleSheet(QString::fromUtf8("font: 500 8pt \"Ubuntu Mono\";"));

        horizontalLayout_5->addWidget(label);

        volumeInt = new QLabel(horizontalLayoutWidget_5);
        volumeInt->setObjectName("volumeInt");
        volumeInt->setStyleSheet(QString::fromUtf8("font: 500 10pt \"Ubuntu\";"));

        horizontalLayout_5->addWidget(volumeInt);

        label_2 = new QLabel(tab_1);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(20, 310, 181, 31));
        label_2->setStyleSheet(QString::fromUtf8("font: 500 8pt \"Ubuntu\";"));
        label_2->setWordWrap(true);
        label_3 = new QLabel(tab_1);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(10, 140, 231, 41));
        label_3->setStyleSheet(QString::fromUtf8("font: 500 8pt \"Ubuntu\";"));
        label_3->setWordWrap(true);
        label_4 = new QLabel(tab_1);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(10, 20, 241, 51));
        label_4->setStyleSheet(QString::fromUtf8("font: 500 8pt \"Ubuntu\";"));
        label_4->setWordWrap(true);
        progressBar = new QProgressBar(tab_1);
        progressBar->setObjectName("progressBar");
        progressBar->setGeometry(QRect(300, 70, 31, 331));
        progressBar->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        progressBar->setValue(0);
        progressBar->setTextVisible(false);
        progressBar->setOrientation(Qt::Orientation::Vertical);
        tabWidget->addTab(tab_1, QString());
        progressBar->raise();
        outputVolumeSlider->raise();
        horizontalLayoutWidget->raise();
        horizontalLayoutWidget_2->raise();
        horizontalLayoutWidget_5->raise();
        label_2->raise();
        label_3->raise();
        label_4->raise();
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        calendarWidget = new QCalendarWidget(tab_2);
        calendarWidget->setObjectName("calendarWidget");
        calendarWidget->setGeometry(QRect(0, 70, 331, 231));
        dial = new QDial(tab_2);
        dial->setObjectName("dial");
        dial->setGeometry(QRect(0, 340, 91, 91));
        dial->setMaximumSize(QSize(16777215, 16777215));
        dial->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 0, 100);"));
        dial->setMaximum(1000);
        dateInt = new QLabel(tab_2);
        dateInt->setObjectName("dateInt");
        dateInt->setGeometry(QRect(30, 315, 271, 16));
        dateInt->setStyleSheet(QString::fromUtf8("font: 500 10pt \"Ubuntu\";"));
        label_7 = new QLabel(tab_2);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(10, 10, 241, 41));
        label_7->setStyleSheet(QString::fromUtf8("font: 500 8pt \"Ubuntu\";"));
        label_7->setWordWrap(true);
        lcdNumber = new QLCDNumber(tab_2);
        lcdNumber->setObjectName("lcdNumber");
        lcdNumber->setGeometry(QRect(90, 350, 81, 31));
        lcdNumber->setStyleSheet(QString::fromUtf8("font: 700 \"Ubuntu\";\n"
"color: rgb(0, 0, 0);\n"
"background-color: rgb(20,100,100);"));
        label_9 = new QLabel(tab_2);
        label_9->setObjectName("label_9");
        label_9->setGeometry(QRect(200, 340, 141, 81));
        label_9->setStyleSheet(QString::fromUtf8("font: 500 8pt \"Ubuntu\";\n"
"color: rgb(0, 0, 0);"));
        label_9->setWordWrap(true);
        tabWidget->addTab(tab_2, QString());
        calendarWidget->raise();
        dateInt->raise();
        label_7->raise();
        lcdNumber->raise();
        dial->raise();
        label_9->raise();
        tab_3 = new QWidget();
        tab_3->setObjectName("tab_3");
        listWidget = new QListWidget(tab_3);
        listWidget->setObjectName("listWidget");
        listWidget->setGeometry(QRect(50, 210, 251, 192));
        addList = new QCommandLinkButton(tab_3);
        addList->setObjectName("addList");
        addList->setGeometry(QRect(160, 170, 141, 31));
        addList->setStyleSheet(QString::fromUtf8("font: 600 10pt \"URW Bookman\";\n"
"color: rgb(0, 0, 0);"));
        QIcon icon(QIcon::fromTheme(QIcon::ThemeIcon::ListAdd));
        addList->setIcon(icon);
        listEdit = new QLineEdit(tab_3);
        listEdit->setObjectName("listEdit");
        listEdit->setGeometry(QRect(50, 90, 251, 71));
        rmList = new QCommandLinkButton(tab_3);
        rmList->setObjectName("rmList");
        rmList->setGeometry(QRect(50, 170, 101, 31));
        rmList->setStyleSheet(QString::fromUtf8("font: 600 10pt \"URW Bookman\";\n"
"color: rgb(0, 0, 0);"));
        QIcon icon1(QIcon::fromTheme(QIcon::ThemeIcon::ListRemove));
        rmList->setIcon(icon1);
        label_8 = new QLabel(tab_3);
        label_8->setObjectName("label_8");
        label_8->setGeometry(QRect(50, 20, 251, 61));
        label_8->setStyleSheet(QString::fromUtf8("font: 500 8pt \"Ubuntu\";\n"
"color: rgb(0, 0, 0);"));
        label_8->setWordWrap(true);
        tabWidget->addTab(tab_3, QString());
        textEdit = new QTextEdit(centralwidget);
        textEdit->setObjectName("textEdit");
        textEdit->setGeometry(QRect(360, 60, 211, 271));
        textEdit->setStyleSheet(QString::fromUtf8("font: 500 10pt \"Ubuntu\";\n"
"color:rgb(0, 0, 0);\n"
"background-color: rgb(154, 153, 150);"));
        label_6 = new QLabel(centralwidget);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(360, 340, 211, 31));
        label_6->setStyleSheet(QString::fromUtf8("font: 500 8pt \"Ubuntu\";\n"
"color: rgb(0, 0, 0);"));
        label_6->setWordWrap(true);
        pushButton = new QPushButton(centralwidget);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(360, 390, 211, 41));
        pushButton->setStyleSheet(QString::fromUtf8("font: 600 10pt \"URW Bookman\";\n"
"color: rgb(0, 0, 0);"));
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(360, 10, 211, 41));
        label_5->setStyleSheet(QString::fromUtf8("font: 500 8pt \"Ubuntu\";\n"
"color: rgb(0, 0, 0);"));
        label_5->setWordWrap(true);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menuHallintapaneeli = new QMenu(menubar);
        menuHallintapaneeli->setObjectName("menuHallintapaneeli");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuHallintapaneeli->menuAction());

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        volumeLabel->setText(QCoreApplication::translate("MainWindow", "  \303\204\303\244net:", nullptr));
        volumeOnOff->setText(QCoreApplication::translate("MainWindow", "P\303\244\303\244ll\303\244", nullptr));
        defaultDeviceLabel->setText(QCoreApplication::translate("MainWindow", "  Oletuslaite:", nullptr));
        headphones->setText(QCoreApplication::translate("MainWindow", "Kuulokkeet", nullptr));
        speakers->setText(QCoreApplication::translate("MainWindow", "Kaiutin", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\303\204\303\244nenvoimakkuus:", nullptr));
        volumeInt->setText(QString());
        label_2->setText(QCoreApplication::translate("MainWindow", "Vertical Slider p\303\244ivitt\303\244\303\244 reealiajassa arvon erilliseen labeliin.", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "radioButton: vastaava checkBoxista, mutta kun asetettu samaan layouttiin, automaattisesti vain toinen voi olla valittuna.", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "checkButton: pystyy ruksittamaan ruudun, ja t\303\244h\303\244n voi koodissa liitt\303\244\303\244 toiminnallisuuksia, jotka joko toimivat tai eiv\303\244t riippuen laatikon tilasta.", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_1), QCoreApplication::translate("MainWindow", "Tab 1", nullptr));
        dateInt->setText(QString());
        label_7->setText(QCoreApplication::translate("MainWindow", "calendarWidget: pystyt valitsemaan haluamasi p\303\244iv\303\244m\303\244\303\244r\303\244n, ja se tulostuu erilliselle labelille.", nullptr));
        label_9->setText(QCoreApplication::translate("MainWindow", "QDialilla voi s\303\244\303\244t\303\244\303\244 desimaaliluvun 0-100 v\303\244lilt\303\244 ja se p\303\244ivittyy reaaliajassa QLCDNumberiin", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("MainWindow", "Tab 2", nullptr));
        addList->setText(QCoreApplication::translate("MainWindow", "Add to the List", nullptr));
        rmList->setText(QCoreApplication::translate("MainWindow", "Remove", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "T\303\244ss\303\244 voi lis\303\244t\303\244 QLineEditiin teksti\303\244, ja painettua \"Add to the list\" lis\303\244t\303\244\303\244n se QListWidgettiin. Remove napilla voi poistaa lis\303\244tyn itemin.", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_3), QCoreApplication::translate("MainWindow", "Tab 3", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "PushButton: p\303\244ivitt\303\244\303\244 kaikkien widgettien arvot yll\303\244 olevaan tekstikentt\303\244\303\244n.", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "P\303\244ivit\303\244 yhteenveto", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "TextEdit: p\303\244ivitt\303\244\303\244 alla olevaa nappia painamalla muiden widgettien arvot.", nullptr));
        menuHallintapaneeli->setTitle(QCoreApplication::translate("MainWindow", "Hallintapaneeli", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
