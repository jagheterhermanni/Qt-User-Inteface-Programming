#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "clock-widget.h"
#include <QMessageBox>
#include <QAction>
#include <QSplitter>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QStringConverter>
#include <QFileInfo>
#include <QToolBar>
#include <QTextCursor>
#include <QTextBlock>
#include <QTextDocument>
#include <QToolButton>
#include <QTimer>
#include <QTime>
#include <QDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QDateTime>

static const QString kFilter = "Markdown files (*.md);;Text files (*.txt);;All files (*)";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);

    this->setWindowTitle("Unsaved document");

    // If modifications to the text has been made,
    // the * will appear before the file name
    connect(ui->textEditor->document(), &QTextDocument::modificationChanged,
            this, [this](bool modified) {
                QString title = windowTitle();
                if (modified && !title.startsWith("*"))
                    setWindowTitle("*" + title);
                else if (!modified && title.startsWith("*"))
                    setWindowTitle(title.mid(1));
            });

    // Forces the Undo and Redo enabled, even if it's false in Designer
    ui->textEditor->setUndoRedoEnabled(true);

    QToolBar *fmt = addToolBar("Format");
    fmt->setMovable(false);

// This section was helped by Claude AI
    // Headings/Titles
    fmt->addAction("H1", this, [this]() { prefixLines("# "); });
    fmt->addAction("H2", this, [this]() { prefixLines("## "); });
    fmt->addAction("H3", this, [this]() { prefixLines("### "); });
    fmt->addSeparator();
    // Bold style
    QAction *bold = fmt->addAction("B", this, [this]() { wrapSelection("**", "**", "bold text"); });
    bold->setShortcut(QKeySequence::Bold);                    // Ctrl+B
    bold->setToolTip("Bold (Ctrl+B)");
    // Italic style
    QAction *italic = fmt->addAction("I", this, [this]() { wrapSelection("*", "*", "italic text"); });
    italic->setShortcut(QKeySequence::Italic);                // Ctrl+I
    italic->setToolTip("Italic (Ctrl+I)");
    // Strikethrough style
    fmt->addAction("S", this, [this]() { wrapSelection("~~", "~~", "strikethrough"); }) ->setToolTip("Strikethrough");
    // Code-block style
    fmt->addAction("Code", this, [this]() { wrapSelection("`", "`", "code"); });
    fmt->addSeparator();
    // Lists, quote, link -styles
    fmt->addAction("• List", this, [this]() { prefixLines("- "); });
    fmt->addAction("1. List", this, [this]() { prefixLines("1. "); });
    fmt->addAction("Quote", this, [this]() { prefixLines("> "); });
    fmt->addAction("Link", this, [this]() { wrapSelection("[", "](https://)", "link text"); });
    fmt->addAction("—", this, [this]() { ui->textEditor->insertPlainText("\n---\n"); }) ->setToolTip("Horizontal line");
///^^^
    //Digital clock on the right side of the toolbar
    // An empty expanding widget forces the clock to the right side
    auto *spacer = new QWidget;
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    fmt->addWidget(spacer);

    clockButton = new QToolButton;
    clockButton->setAutoRaise(true);
    clockButton->setMinimumWidth(90); // stops the toolbar from acting weird as digits change
    QFont clockFont = clockButton->font();
    clockFont.setBold(true);
    clockFont.setPointSize(clockFont.pointSize() + 2);
    clockButton->setFont(clockFont);
    fmt->addWidget(clockButton);

    // When clicking the digital clock, opens analog clock window
    connect(clockButton, &QToolButton::clicked, this, &MainWindow::showAnalogClock);

    // Refreshing the digital display every second
    auto *tick = new QTimer(this);
    connect(tick, &QTimer::timeout, this, &MainWindow::updateClock);
    tick->start(1000);
    updateClock(); // show the time immediately, without waiting a second

    // Connects the 'file' actions to functions
    connect(ui->newFile, &QAction::triggered, this, &MainWindow::onNewFileTriggered);
    connect(ui->openFile, &QAction::triggered, this, &MainWindow::onOpenFileTriggered);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::onActionSaveTriggered);

    // Connects the 'edit' actions to QTextEdit slots
    connect(ui->actionCut, &QAction::triggered, ui->textEditor, &QTextEdit::cut);
    connect(ui->actionCopy, &QAction::triggered, ui->textEditor, &QTextEdit::copy);
    connect(ui->actionPaste, &QAction::triggered, ui->textEditor, &QTextEdit::paste);
    connect(ui->actionSelect_All, &QAction::triggered, ui->textEditor, &QTextEdit::selectAll);
    connect(ui->actionUndo, &QAction::triggered, ui->textEditor, &QTextEdit::undo);
    connect(ui->actionRedo, &QAction::triggered, ui->textEditor, &QTextEdit::redo);

    // Shortcuts: it should pick the right keys on every platform
    ui->actionCut->setShortcut(QKeySequence::Cut); // ctrl+x
    ui->actionCopy->setShortcut(QKeySequence::Copy); // ctrl+c
    ui->actionPaste->setShortcut(QKeySequence::Paste); // ctrl+v
    ui->actionUndo->setShortcut(QKeySequence::Undo); // ctrl+z
    ui->actionRedo->setShortcut(QKeySequence::Redo); // ctrl+y / ctrl+shift+z
    ui->actionSelect_All->setShortcut(QKeySequence::SelectAll); // ctrl+a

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
    QAction *menuInfo = new QAction("Info", this);
    menuBar()->addAction(menuInfo);
    //When Info is clicked, calls the showInfo() function
    connect(menuInfo, &QAction::triggered, this, &MainWindow::showInfo);

    // Splitter: as I'm doing markdown Editor, I need an preview textbox,
    // and with horizontal splitter, I can have the editor and preview next to each other,
    // and the user can resize them on the go.
    auto *splitter = new QSplitter(Qt::Horizontal, this); //Create the horizontal splitter
    splitter->addWidget(ui->textEditor); //add textEditor to the splitter
    splitter->addWidget(ui->textPreview); //add textPreview to the splitter
    setCentralWidget(splitter); //set the splitter to fill the whole window automatically
    splitter->setSizes({500, 300}); //the default size for editor and preview

    // Sets the whole window size, it can be modified by user
    resize(700, 400);
    setMinimumSize(400, 200);

    // Live preview. Every time the editor text changes, the preview renders it as Markdown.
    connect(ui->textEditor, &QTextEdit::textChanged, this, [this]() {
        ui->textPreview->setMarkdown(ui->textEditor->toPlainText());
    });
}

// showInfo() opens QMessageBox, which shows information about the program
void MainWindow::showInfo() {
    QMessageBox box(this);
    box.setWindowTitle("Markdown tekstieditori (.md)");
    box.setIcon(QMessageBox::Information);
    box.setTextFormat(Qt::RichText);   // tells Qt to read the text as HTML
    box.setText(
        "<p><b>Versio:</b> 1.0</p>"
        "<p><b>Ominaisuudet:</b></p>"
        "<ul>"
        "<li>Editori tukee Markdown-tyylikieltä.</li>"
        "<li>Preview-ikkuna näyttää reaaliajassa tyylitellyn tekstin.</li>"
        "<li>Ihan kaikki tyylit eivät näy täydellisesti, kuten <code>``</code>-koodikentät, "
        "mutta suurimmilta osin toimii kuten pitääkin.</li>"
        "<li><b>Cut, Copy, Paste</b> löytyy, ja ne toimivat myös näppäimistön shortcuteilla.</li>"
        "<li><b>Undo</b> ja <b>Redo</b> löytyvät, ja myös niiden shortcutit toimivat.</li>"
        "<li><b>Save, Open</b> ja <b>New</b> löytyvät File-valikon alta, mutta niille ei ole shortcuttia.</li>"
        "</ul>"
        "<p><b>Huomioita:</b></p>"
        "<ul>"
        "<li>Kun ohjelmaa ajaessa aukaisee analogisen kellon näkymän ensimmäistä kertaa, "
        "ohjelman sijainti ja koko palautuu oletusasentoon. Tämä tapahtuu vain ensimmäisellä kerralla.</li>"
        "<li>Kellon aika otetaan käyttäjän tietokoneen kellosta, eikä sitä voi muokata itse.</li>"
        "<li>Jos ohjelman sulkee oikealta ruksista, se ei kysy onko ohjelmaa tallennettu "
        "vaan sulkeutuu suoraan, hävittäen mahdolliset muutokset.</li>"
        "<li>Tekstin väriä ei voi vaihtaa.</li>"
        "</ul>"
        );
    box.addButton("Palaa editoriin", QMessageBox::AcceptRole);
    box.exec();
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
    ui->textEditor->document()->setModified(false); // Resets the setModified tag for saved file
    this->setWindowTitle(QFileInfo(fileName).fileName());
}

// Opening existing .md file from file explorer
void MainWindow::onOpenFileTriggered() {
    if (ui->textEditor->document()->isModified()) {
        auto answer = QMessageBox::question(
            this, "Unsaved changes", "Discard current changes and open existing File?",
            QMessageBox::Yes | QMessageBox::No);
        if (answer != QMessageBox::Yes)
            return;
    }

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
    ui->textEditor->document()->setModified(false); // Resets the setModified tag for the file you opened
    this->setWindowTitle(QFileInfo(fileName).fileName());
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
    this->setWindowTitle("Unsaved document");
}

// This section was helped by Claude AI
// This bolds the highlighted text, 'word' to '**word**'
// With no highlight, puts a placeholder and highlights it so the user can type over it.
void MainWindow::wrapSelection(const QString &left, const QString &right, const QString &placeholder) {
    QTextCursor c = ui->textEditor->textCursor();
    c.beginEditBlock(); // makes the whole change 1 undo step
    if (c.hasSelection()) {
        QString sel = c.selectedText();
        sel.replace(QChar::ParagraphSeparator, '\n'); // selectedText() uses a special char for newlines
        c.insertText(left + sel + right);
    } else {
        int start = c.position();
        c.insertText(left + placeholder + right);
        c.setPosition(start + left.size()); // selects the placeholder
        c.setPosition(start + left.size() + placeholder.size(), QTextCursor::KeepAnchor);
    }
    c.endEditBlock();
    ui->textEditor->setTextCursor(c);
    ui->textEditor->setFocus(); // gives focus back to the editor
}

// This section was helped by Claude AI
// Adds a prefix to the start of every highlighted line
// 'text' to '# text', '- text', '> text' etc..
void MainWindow::prefixLines(const QString &prefix) {
    QTextCursor c = ui->textEditor->textCursor();
    QTextDocument *doc = ui->textEditor->document();

    QTextBlock block = doc->findBlock(c.selectionStart());
    QTextBlock last  = doc->findBlock(c.selectionEnd());

    c.beginEditBlock();
    while (true) {
        QTextCursor lineStart(block); // cursor at the start of this line
        lineStart.insertText(prefix);
        if (block == last) break;
        block = block.next();
    }
    c.endEditBlock();
    ui->textEditor->setFocus();
}

// Updates the digital clock in the toolbar
// The clock uses users computers time
void MainWindow::updateClock() {
    clockButton->setText(QTime::currentTime().toString("HH:mm:ss"));
    clockButton->setToolTip("Click for analog clock");
}

// Popup window with the analog clock
void MainWindow::showAnalogClock() {
    QDialog dlg(this);
    dlg.setWindowTitle("Clock");

    auto *layout = new QVBoxLayout(&dlg);

    auto *clock = new ClockWidget;
    clock->setMinimumSize(250, 250);
    layout->addWidget(clock, 1); // the clock takes the spare space

    auto *label = new QLabel(QDateTime::currentDateTime().toString("dddd d.M.yyyy"));
    label->setAlignment(Qt::AlignCenter);
    layout->addWidget(label);

    dlg.exec(); // blocks the editor until the popup is closed
}
