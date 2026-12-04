/********************************************************************************
** Form generated from reading UI file 'tasked.ui'
**
** Created by: Qt User Interface Compiler version 6.8.7
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TASKED_H
#define UI_TASKED_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Tasked
{
public:
    QAction *newFile;
    QAction *openFile;
    QAction *actionSave;
    QAction *actionCut;
    QAction *actionCopy;
    QAction *actionPaste;
    QAction *actionUndo;
    QAction *actionRedo;
    QAction *actionSelect_All;
    QWidget *centralwidget;
    QTextBrowser *textEditor;
    QTextBrowser *textPreview;
    QMenuBar *menubar;
    QMenu *fileMenu;
    QMenu *editMenu;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *Tasked)
    {
        if (Tasked->objectName().isEmpty())
            Tasked->setObjectName("Tasked");
        Tasked->resize(800, 600);
        newFile = new QAction(Tasked);
        newFile->setObjectName("newFile");
        QIcon icon(QIcon::fromTheme(QIcon::ThemeIcon::DocumentNew));
        newFile->setIcon(icon);
        newFile->setMenuRole(QAction::MenuRole::NoRole);
        openFile = new QAction(Tasked);
        openFile->setObjectName("openFile");
        QIcon icon1(QIcon::fromTheme(QIcon::ThemeIcon::DocumentOpen));
        openFile->setIcon(icon1);
        actionSave = new QAction(Tasked);
        actionSave->setObjectName("actionSave");
        QIcon icon2(QIcon::fromTheme(QIcon::ThemeIcon::DocumentSave));
        actionSave->setIcon(icon2);
        actionCut = new QAction(Tasked);
        actionCut->setObjectName("actionCut");
        QIcon icon3(QIcon::fromTheme(QIcon::ThemeIcon::EditCut));
        actionCut->setIcon(icon3);
        actionCopy = new QAction(Tasked);
        actionCopy->setObjectName("actionCopy");
        QIcon icon4(QIcon::fromTheme(QIcon::ThemeIcon::EditCopy));
        actionCopy->setIcon(icon4);
        actionPaste = new QAction(Tasked);
        actionPaste->setObjectName("actionPaste");
        QIcon icon5(QIcon::fromTheme(QIcon::ThemeIcon::EditPaste));
        actionPaste->setIcon(icon5);
        actionUndo = new QAction(Tasked);
        actionUndo->setObjectName("actionUndo");
        QIcon icon6(QIcon::fromTheme(QIcon::ThemeIcon::EditUndo));
        actionUndo->setIcon(icon6);
        actionRedo = new QAction(Tasked);
        actionRedo->setObjectName("actionRedo");
        QIcon icon7(QIcon::fromTheme(QIcon::ThemeIcon::EditRedo));
        actionRedo->setIcon(icon7);
        actionSelect_All = new QAction(Tasked);
        actionSelect_All->setObjectName("actionSelect_All");
        QIcon icon8(QIcon::fromTheme(QIcon::ThemeIcon::EditSelectAll));
        actionSelect_All->setIcon(icon8);
        centralwidget = new QWidget(Tasked);
        centralwidget->setObjectName("centralwidget");
        textEditor = new QTextBrowser(centralwidget);
        textEditor->setObjectName("textEditor");
        textEditor->setGeometry(QRect(10, 10, 256, 192));
        textEditor->setUndoRedoEnabled(true);
        textEditor->setReadOnly(false);
        textPreview = new QTextBrowser(centralwidget);
        textPreview->setObjectName("textPreview");
        textPreview->setGeometry(QRect(270, 10, 256, 192));
        textPreview->setReadOnly(false);
        Tasked->setCentralWidget(centralwidget);
        menubar = new QMenuBar(Tasked);
        menubar->setObjectName("menubar");
        fileMenu = new QMenu(menubar);
        fileMenu->setObjectName("fileMenu");
        editMenu = new QMenu(menubar);
        editMenu->setObjectName("editMenu");
        Tasked->setMenuBar(menubar);
        statusbar = new QStatusBar(Tasked);
        statusbar->setObjectName("statusbar");
        Tasked->setStatusBar(statusbar);

        menubar->addAction(fileMenu->menuAction());
        menubar->addAction(editMenu->menuAction());
        fileMenu->addAction(newFile);
        fileMenu->addAction(openFile);
        fileMenu->addAction(actionSave);
        editMenu->addAction(actionCut);
        editMenu->addAction(actionCopy);
        editMenu->addAction(actionPaste);
        editMenu->addAction(actionUndo);
        editMenu->addAction(actionRedo);
        editMenu->addAction(actionSelect_All);

        retranslateUi(Tasked);

        QMetaObject::connectSlotsByName(Tasked);
    } // setupUi

    void retranslateUi(QMainWindow *Tasked)
    {
        Tasked->setWindowTitle(QCoreApplication::translate("Tasked", "Tasked", nullptr));
        newFile->setText(QCoreApplication::translate("Tasked", "New", nullptr));
        openFile->setText(QCoreApplication::translate("Tasked", "Open", nullptr));
        actionSave->setText(QCoreApplication::translate("Tasked", "Save", nullptr));
        actionCut->setText(QCoreApplication::translate("Tasked", "Cut", nullptr));
        actionCopy->setText(QCoreApplication::translate("Tasked", "Copy", nullptr));
        actionPaste->setText(QCoreApplication::translate("Tasked", "Paste", nullptr));
        actionUndo->setText(QCoreApplication::translate("Tasked", "Undo", nullptr));
        actionRedo->setText(QCoreApplication::translate("Tasked", "Redo", nullptr));
        actionSelect_All->setText(QCoreApplication::translate("Tasked", "Select All", nullptr));
        fileMenu->setTitle(QCoreApplication::translate("Tasked", "File", nullptr));
        editMenu->setTitle(QCoreApplication::translate("Tasked", "Edit", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Tasked: public Ui_Tasked {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TASKED_H
