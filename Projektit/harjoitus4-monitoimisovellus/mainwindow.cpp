#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QAction>
#include <QSplitter>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QStringConverter>
#include <QFileInfo>

static const QString kFilter = "Markdown files (*.md);;Text files (*.txt);;All files (*)";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);
    connect(ui->newFile, &QAction::triggered, this, &MainWindow::onNewFileTriggered);
    connect(ui->openFile, &QAction::triggered, this, &MainWindow::onOpenFileTriggered);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::onActionSaveTriggered);

    // Stylesheet sets the style for each element
    setStyleSheet(R"(
    #textEditor {
        background-color: #d3d3d3;
        color: #000000;
    }
    #textPreview {
        background-color: #ffffff;
        color: #000000;
    }
    )");

// Creates the Info button to the QMenuBar, next to File and Edit menu buttons
    QAction *infoAction = new QAction("Info", this);
    menuBar()->addAction(infoAction);
    //When Info is clicked, calls the showInfo() function
    connect(infoAction, &QAction::triggered, this, &MainWindow::showInfo);

// Splitter: as I'm doing markdown Editor, I need an preview textbox,
// and with horizontal splitter, I can have the editor and preview next to each other,
// and the user can resize them on the go.
    auto *splitter = new QSplitter(Qt::Horizontal, this); //Create the horizontal splitter
    splitter->addWidget(ui->textEditor); //add textEditor to the splitter
    splitter->addWidget(ui->textPreview); //add textPreview to the splitter
    setCentralWidget(splitter); //set the splitter to fill the whole window automatically
    splitter->setSizes({500, 300}); //the default size for editor and preview

// Live preview. Every time the editor text changes, the preview renders it as Markdown.
    connect(ui->textEditor, &QTextEdit::textChanged, this, [this]() {
        ui->textPreview->setMarkdown(ui->textEditor->toPlainText());
    });
}

// showInfo() opens QMessageBox, which shows information about the program
void MainWindow::showInfo() {
    QMessageBox::information (
        this, "Info", "Markdown tekstieditori (.md).\nVersio 0.2"
        );
}

MainWindow::~MainWindow() {
    delete ui;
}

// Saving current file as .md file
void MainWindow::onActionSaveTriggered() {
    QString fileName = QFileDialog::getSaveFileName(
        this, "Save file", "", kFilter); // Uses kFilter, so .md is the default
    if (fileName.isEmpty())
        return;

// If the user doesnt declare extension, add .md
    if (QFileInfo(fileName).suffix().isEmpty())
        fileName += ".md";

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Couldn't save the file:\n" + file.errorString());
        return;
    }
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << ui->textEditor->toPlainText();
}

// Opening existing .md file from file explorer
void MainWindow::onOpenFileTriggered() {
    QString fileName = QFileDialog::getOpenFileName (this, "Open file", "", kFilter);
    if (fileName.isEmpty()) // Basically, if user cancels the process
        return;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Could not open the file:\n" + file.errorString());
        return;
    }
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    ui->textEditor->setPlainText(in.readAll()); // Sends the .md to textEditor
}

// Creating new empty file
void MainWindow::onNewFileTriggered() {
    // Let's check if document had been modified after saving
    if (ui->textEditor->document()->isModified()) {
        auto answer = QMessageBox::question(
            this, "Unsaved changes", "Discard current changes and open new File?",
            QMessageBox::Yes | QMessageBox::No);
        if (answer != QMessageBox::Yes)
            return;
    }
    ui->textEditor->clear();
    ui->textEditor->document()->setModified(false); // Resets the setModified tag for new file
}
