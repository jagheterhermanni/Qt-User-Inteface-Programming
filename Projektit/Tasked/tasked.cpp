#include "tasked.h"
#include "ui_tasked.h"
#include <QMessageBox>
#include <QAction>
#include <QSplitter>
#include <QFile>
#include <QTextStream>
#include <QStringConverter>
#include <QFileInfo>
#include <QToolBar>
#include <QTextCursor>
#include <QTextBlock>
#include <QTextDocument>
#include <QStackedWidget>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMenu>
#include <QDir>
#include <QCoreApplication>
#include <QRegularExpression>
#include <QCloseEvent>
#include <QShortcut>
#include <QSignalBlocker>
#include <QTimer>
#include <QAbstractItemView>
#include <QAbstractItemModel>

namespace {
// The leading spaces of a task line, stored in each row so nesting survives a save
    constexpr int IndentRole = Qt::UserRole + 2;
// Characters that are not allowed in file names
    const QRegularExpression &badFileChars() {
        static const QRegularExpression re("[\\\\/:*?\"<>|]");
        return re;
    }
}

Tasked::Tasked(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Tasked) {
    ui->setupUi(this);

    this->setWindowTitle("Tasked - Lists");

    // Forces the Undo and Redo enabled, even if it's false in Designer
    ui->textEditor->setUndoRedoEnabled(true);

    // Navigation toolbar: back to lists + switch between checklist and text
    m_navToolbar = addToolBar("Navigation");
    m_navToolbar->setMovable(false);
    m_navToolbar->addAction("← Lists", this, [this]() { showHome(); });
    m_navToolbar->addSeparator();
    m_modeAction = m_navToolbar->addAction("Edit as text", this, [this]() {
        if (m_stack->currentIndex() == 1)
            showTextMode();
        else
            showChecklistMode();
    });
    m_modeAction->setToolTip("Switch between the checklist and the raw markdown text");

    // Formatting toolbar (only visible in text mode)
    m_fmtToolbar = addToolBar("Format");
    QToolBar *fmt = m_fmtToolbar;
    fmt->setMovable(false);

    // Bold style
    QAction *bold = fmt->addAction("B", this, [this]() { wrapSelection("**", "**", "bold text"); });
    bold->setShortcut(QKeySequence::Bold);// Ctrl+B
    bold->setToolTip("Bold (Ctrl+B)");
    // Italic style
    QAction *italic = fmt->addAction("I", this, [this]() { wrapSelection("*", "*", "italic text"); });
    italic->setShortcut(QKeySequence::Italic); // Ctrl+I
    italic->setToolTip("Italic (Ctrl+I)");
    fmt->addSeparator();
    // List and checklist item
    fmt->addAction("• List", this, [this]() { prefixLines("- "); });
    fmt->addAction("☐ Task", this, [this]() { prefixLines("- [ ] "); }) ->setToolTip("Checklist item");

    // File menu: New = create a new list, Open = go back to all lists
    ui->newFile->setText("New list");
    ui->openFile->setText("All lists");
    connect(ui->newFile, &QAction::triggered, this, &Tasked::onNewList);
    connect(ui->openFile, &QAction::triggered, this, &Tasked::showHome);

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

    // Creates the Info button to the QMenuBar, next to File and Edit menu buttons
    QAction *menuInfo = new QAction("Info", this);
    menuBar()->addAction(menuInfo);
    //When Info is clicked, calls the showInfo() function
    connect(menuInfo, &QAction::triggered, this, &Tasked::showInfo);

    // Splitter: editor and preview next to each other (text mode)
    auto *splitter = new QSplitter(Qt::Horizontal);
    splitter->addWidget(ui->textEditor);
    splitter->addWidget(ui->textPreview);
    splitter->setSizes({300, 300});

    // Home view: shows all lists + "New list" button
    auto *homePage = new QWidget;
    auto *homeLayout = new QVBoxLayout(homePage);

    auto *heading = new QLabel("<h3>My lists</h3>");
    homeLayout->addWidget(heading);

    m_listWidget = new QListWidget;
    QFont homeFont = m_listWidget->font();
    homeFont.setPointSize(13);
    m_listWidget->setFont(homeFont);
    homeLayout->addWidget(m_listWidget);

    // Button for adding new empty list
    auto *newButton = new QPushButton("+ New list");
    homeLayout->addWidget(newButton);
    connect(newButton, &QPushButton::clicked, this, &Tasked::onNewList);

    // Double-click (or Enter) opens the list
    connect(m_listWidget, &QListWidget::itemActivated, this, [this](QListWidgetItem *item) {
        openList(item->data(Qt::UserRole).toString());
    });

    // Right-click menu: rename / delete
    m_listWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_listWidget, &QListWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
        QListWidgetItem *item = m_listWidget->itemAt(pos);
        if (!item) return;
        const QString path = item->data(Qt::UserRole).toString();

        QMenu menu(this);
        QAction *renameAct = menu.addAction("Rename");
        QAction *deleteAct = menu.addAction("Delete");
        QAction *chosen = menu.exec(m_listWidget->viewport()->mapToGlobal(pos));

        if (chosen == renameAct) {
            bool ok;
            QString name = QInputDialog::getText(this, "Rename list", "New name:",
                                                 QLineEdit::Normal,
                                                 QFileInfo(path).completeBaseName(), &ok).trimmed();
            if (!ok || name.isEmpty()) return;
            name.replace(badFileChars(), "_");
            const QString newPath = listsDir() + "/" + name + ".md";
            if (QFile::exists(newPath)) {
                QMessageBox::warning(this, "Exists", "A list with that name already exists.");
                return;
            }
            QFile::rename(path, newPath);
            refreshLists();
        } else if (chosen == deleteAct) {
            auto answer = QMessageBox::question(
                this, "Delete list",
                "Delete \"" + QFileInfo(path).completeBaseName() + "\" permanently?",
                QMessageBox::Yes | QMessageBox::No);
            if (answer == QMessageBox::Yes) {
                QFile::remove(path);
                refreshLists();
            }
        }
    });

    //Checklist view: "To Do" list on top, "Ready" list below, scrollbar at the bottom
    auto *checkPage = new QWidget;
    auto *checkLayout = new QVBoxLayout(checkPage);

    m_todoLabel = new QLabel;
    m_readyLabel = new QLabel;
    m_todoList = new QListWidget;
    m_readyList = new QListWidget;
    setupTaskList(m_todoList);
    setupTaskList(m_readyList);

    checkLayout->addWidget(m_todoLabel);
    checkLayout->addWidget(m_todoList, 3);
    checkLayout->addWidget(m_readyLabel);
    checkLayout->addWidget(m_readyList, 2);

    auto *addRow = new QHBoxLayout;
    m_addEdit = new QLineEdit;
    m_addEdit->setPlaceholderText("Add an item and press Enter…");
    auto *addButton = new QPushButton("Add");
    addRow->addWidget(m_addEdit, 1);
    addRow->addWidget(addButton);
    checkLayout->addLayout(addRow);

    connect(m_addEdit, &QLineEdit::returnPressed, this, &Tasked::addFromInput);
    connect(addButton, &QPushButton::clicked, this, &Tasked::addFromInput);
    updateSectionLabels();

    // Stacked widget: 0 = home, 1 = checklist, 2 = text editor
    m_stack = new QStackedWidget(this);
    m_stack->addWidget(homePage); // index 0
    m_stack->addWidget(checkPage);// index 1
    m_stack->addWidget(splitter); // index 2
    setCentralWidget(m_stack);

    // Sets the whole window size, it can be modified by user
    resize(350, 450);
    setMinimumSize(200, 300);

    // Live preview + autosave. Every time the editor text changes,
    // the preview renders it as Markdown and (in text mode) the file is saved.
    connect(ui->textEditor, &QTextEdit::textChanged, this, [this]() {
        ui->textPreview->setMarkdown(ui->textEditor->toPlainText());
        if (m_stack->currentIndex() == 2)
            saveCurrent();
    });

    // Start at the home view
    m_navToolbar->setVisible(false);
    m_fmtToolbar->setVisible(false);
    ui->editMenu->menuAction()->setVisible(false);
    refreshLists();
    m_stack->setCurrentIndex(0);
}

// showInfo() opens QMessageBox, which shows information about the program
void Tasked::showInfo() {
    QMessageBox box(this);
    box.setWindowTitle("Tasked | Final Project");
    box.setIcon(QMessageBox::Information);
    box.setTextFormat(Qt::RichText);// tells Qt to read the text as HTML
    box.setText(
        "<p><b>Version:</b> 1.5</p>"
        "<p><b>Features:</b></p>"
        "<ul>"
        "<li>The lists are saved as Markdown-files(.md) inside <code>Tasked</code>-directory's <code>lists</code>-folder.</li>"
        "<li>The graphical interface is modern, easy-to-read and simple to navigate.</li>"
        "<li>You can add new list either from the big blue button on the bottom of the window, or from the 'File' options.</li>"
        "<li>You can rename and delete lists and items by right-clicking them.</li>"
        "<li>In a list, you can add items by writing the name on the text-box and pressing 'Enter' or the blue 'Add' button."
        " The item goes into the 'To Do'-section as a checkbox, and when the box is checked, it goes to the 'Ready'-section</li>"
        "<li>The app has *Auto Save* function, so every change is always saved, except the ones made in the 'Text Editor',"
        " there you still need to manually save from the 'File' menu</li>"
        "<li>More detailed information can be found in this projects Github repository, which has all the code and documentation.</li>"
        "<p>Made by: Ville Hautanen</p>"
        "</ul>"
        );
    box.addButton("Go back", QMessageBox::AcceptRole);
    box.exec();
}

Tasked::~Tasked() {
    delete ui;
}

// Folder where all the lists (.md files) live: "lists" is inside the project directory
// "TASKED_PROJECT_DIR" is set at build time
// If it isn't set, or the project folder doesn't exist on this machine, the "lists" folder is created next to the executable
QString Tasked::listsDir() {
#ifdef TASKED_PROJECT_DIR
    QString base = QString::fromUtf8(TASKED_PROJECT_DIR);
    if (!QDir(base).exists())
        base = QCoreApplication::applicationDirPath();
#else
    QString base = QCoreApplication::applicationDirPath();
#endif
    const QString dir = QDir::cleanPath(base + "/lists");
    QDir().mkpath(dir); // creates the folder if it doesn't exist yet
    return dir;
}

// Scans the folder and fills the home view list
void Tasked::refreshLists() {
    m_listWidget->clear();
    QDir dir(listsDir());
    const auto files = dir.entryInfoList({"*.md"}, QDir::Files, QDir::Time); // newest first

    for (const QFileInfo &fi : files) {
        // Count checklist items to show progress
        int total = 0, done = 0;
        QFile f(fi.absoluteFilePath());
        if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&f);
            in.setEncoding(QStringConverter::Utf8);
            while (!in.atEnd()) {
                const QString line = in.readLine().trimmed();
                if (line.startsWith("- [x]", Qt::CaseInsensitive)) {
                    ++total; ++done;
                } else if (line.startsWith("- [ ]") && line != "- [ ]") { // skip empty placeholders
                    ++total;
                }
            }
        }
        QString label = fi.completeBaseName();
        if (total > 0)
            label += QString("  (%1/%2)").arg(done).arg(total);

        auto *item = new QListWidgetItem(label);
        item->setData(Qt::UserRole, fi.absoluteFilePath()); // remember the real path
        m_listWidget->addItem(item);
    }
}

// Asks for a name, creates the .md file and opens it
void Tasked::onNewList() {
    bool ok;
    QString name = QInputDialog::getText(this, "New list", "List name:",
                                         QLineEdit::Normal, "", &ok).trimmed();
    if (!ok || name.isEmpty())
        return;

    name.replace(badFileChars(), "_"); // safe file name
    const QString path = listsDir() + "/" + name + ".md";

    if (QFile::exists(path)) {
        QMessageBox::warning(this, "Exists", "A list with that name already exists.");
        return;
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Couldn't create the list:\n" + file.errorString());
        return;
    }
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << "# " << name << "\n";
    file.close();

    // If editing another list, save it first
    if (m_stack->currentIndex() != 0)
        saveCurrent();

    openList(path);
}

// Loads the list into the checklist view and switches to it
void Tasked::openList(const QString &path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Could not open the list:\n" + file.errorString());
        return;
    }
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    const QString content = in.readAll();
    file.close();

    m_currentPath = path;
    loadChecklist(content);

    setWindowTitle(QFileInfo(path).completeBaseName());
    m_modeAction->setText("Edit as text");
    m_navToolbar->setVisible(true);
    m_fmtToolbar->setVisible(false);
    ui->editMenu->menuAction()->setVisible(false);
    m_stack->setCurrentIndex(1);
    m_addEdit->clear();
    m_addEdit->setFocus();
}

// Saves the open list, then goes back to the home view
void Tasked::showHome() {
    saveCurrent();
    m_currentPath.clear();
    refreshLists();
    m_navToolbar->setVisible(false);
    m_fmtToolbar->setVisible(false);
    ui->editMenu->menuAction()->setVisible(false);
    m_stack->setCurrentIndex(0);
    setWindowTitle("Tasked - Lists");
}

// Writes the current list to its file. No dialog.
// In checklist mode the text is generated from the rows,
// in text mode it comes straight from the editor.
bool Tasked::saveCurrent() {
    if (m_currentPath.isEmpty() || m_stack->currentIndex() == 0)
        return true; // nothing open

    const bool textMode = (m_stack->currentIndex() == 2);
    const QString content = textMode ? ui->textEditor->toPlainText()
                                     : checklistToMarkdown();

    QFile file(m_currentPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        QMessageBox::warning(this, "Error", "Couldn't save the file:\n" + file.errorString());
        return false;
    }
    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out << content;
    return true;
}

// Autosave when the window is closed
void Tasked::closeEvent(QCloseEvent *event) {
    saveCurrent();
    event->accept();
}

// Checklist view
// Shared setup for both the "To Do" and the "Ready" list
void Tasked::setupTaskList(QListWidget *list) {
    QFont font = list->font();
    font.setPointSize(13);
    list->setFont(font);
    list->setSelectionMode(QAbstractItemView::ExtendedSelection);
    list->setDragDropMode(QAbstractItemView::InternalMove); // drag to reorder inside the list
    list->setDefaultDropAction(Qt::MoveAction);
    list->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    list->setStyleSheet("QListWidget::item { padding: 6px; }");
    list->setContextMenuPolicy(Qt::CustomContextMenu);

    // Checking a box or editing the text
    connect(list, &QListWidget::itemChanged, this, [this](QListWidgetItem *item) {
        if (item->text().trimmed().isEmpty()) {
        // Text was erased while editing: remove the row (after the signal has finished)
            QTimer::singleShot(0, this, [this, item]() {
                if (QListWidget *lw = item->listWidget()) {
                    delete lw->takeItem(lw->row(item));
                    updateSectionLabels();
                    saveCurrent();
                }
            });
            return;
        }
        styleItem(item);

        // Box state doesn't match the section -> move the item to the other list
        const bool inReady = (item->listWidget() == m_readyList);
        if ((item->checkState() == Qt::Checked) != inReady) {
            QTimer::singleShot(0, this, [this, item]() { moveToSection(item); });
            return; // moveToSection saves
        }
        saveCurrent();
    });

    // Reordering by drag and drop -> autosave
    connect(list->model(), &QAbstractItemModel::rowsMoved, this, [this]() { saveCurrent(); });

    // Delete key removes the selected rows of this list
    auto *delShortcut = new QShortcut(QKeySequence::Delete, list);
    delShortcut->setContext(Qt::WidgetShortcut);
    connect(delShortcut, &QShortcut::activated, this, [this, list]() { deleteSelectedItems(list); });

    // Right-click menu on rows: edit / delete
    connect(list, &QListWidget::customContextMenuRequested, this, [this, list](const QPoint &pos) {
        QListWidgetItem *item = list->itemAt(pos);
        if (!item) return;
        if (!item->isSelected())
            list->setCurrentItem(item);

        QMenu menu(this);
        QAction *editAct = menu.addAction("Rename");
        QAction *deleteAct = menu.addAction("Delete");
        QAction *chosen = menu.exec(list->viewport()->mapToGlobal(pos));

        if (chosen == editAct)
            list->editItem(item);
        else if (chosen == deleteAct)
            deleteSelectedItems(list);
    });
}

// Reads markdown and builds the rows:
// "- [ ] milk"  -> row in "To Do"
// "- [x] eggs"  -> row in "Ready"
//everything else (headings, notes) is kept in m_extraLines and written back first
void Tasked::loadChecklist(const QString &markdown) {
    static const QRegularExpression taskRe(R"(^(\s*)[-*+]\s+\[([ xX])\]\s?(.*)$)");

    QSignalBlocker b1(m_todoList); //no autosave while loading
    QSignalBlocker b2(m_readyList);
    m_todoList->clear();
    m_readyList->clear();
    m_extraLines.clear();

    const QStringList lines = markdown.split('\n');
    for (QString line : lines) {
        line.remove('\r');
        if (line.trimmed().isEmpty())
            continue; // blank lines are regenerated when saving

        const QRegularExpressionMatch m = taskRe.match(line);
        if (m.hasMatch()) {
            const QString text = m.captured(3).trimmed();
            if (text.isEmpty())
                continue; // skip empty "- [ ] " placeholders
            addTaskItem(text, m.captured(2).toLower() == "x", m.captured(1));
        } else {
            m_extraLines << line;
        }
    }
    updateSectionLabels();
}

// Turns the lists back into markdown: headings/notes, then To Do items, then Ready items
QString Tasked::checklistToMarkdown() const {
    QStringList lines;

    for (const QString &raw : m_extraLines) {
        const bool heading = raw.startsWith('#');
        // Keep a blank line around headings so the markdown renders nicely
        if (heading && !lines.isEmpty() && !lines.last().isEmpty())
            lines << QString();
        lines << raw;
        if (heading)
            lines << QString();
    }
    if (!lines.isEmpty() && !lines.last().isEmpty())
        lines << QString();

    auto appendTasks = [&lines](const QListWidget *list) {
        for (int i = 0; i < list->count(); ++i) {
            const QListWidgetItem *item = list->item(i);
            const bool checked = item->checkState() == Qt::Checked;
            lines << item->data(IndentRole).toString()
                         + (checked ? "- [x] " : "- [ ] ")
                         + item->text().trimmed();
        }
    };
    appendTasks(m_todoList);
    appendTasks(m_readyList);

    return lines.join("\n").trimmed() + "\n";
}

// Creates a row and puts it at the end of "To Do" or "Ready" depending on its state
QListWidgetItem *Tasked::addTaskItem(const QString &text, bool checked, const QString &indent) {
    auto *item = new QListWidgetItem(text);
    item->setData(IndentRole, indent);
    item->setFlags(item->flags() | Qt::ItemIsUserCheckable | Qt::ItemIsEditable);
    item->setCheckState(checked ? Qt::Checked : Qt::Unchecked);
    (checked ? m_readyList : m_todoList)->addItem(item);
    styleItem(item);
    return item;
}

// Done items are greyed out and struck through
void Tasked::styleItem(QListWidgetItem *item) {
    QListWidget *lw = item->listWidget();
    if (!lw)
        return;
    QSignalBlocker blocker(lw); // changing the font must not trigger itemChanged again

    const bool done = item->checkState() == Qt::Checked;
    QFont f = lw->font();
    f.setStrikeOut(done);
    item->setFont(f);

    if (done)
        item->setForeground(Qt::gray);
    else
        item->setData(Qt::ForegroundRole, QVariant()); // back to the default color
}

// Moves an item between "To Do" and "Ready" to match its checkbox
void Tasked::moveToSection(QListWidgetItem *item) {
    QListWidget *src = item->listWidget();
    if (!src)
        return;
    const bool done = item->checkState() == Qt::Checked;
    QListWidget *dst = done ? m_readyList : m_todoList;
    if (src == dst)
        return;

    {
        QSignalBlocker b1(m_todoList);
        QSignalBlocker b2(m_readyList);
        src->takeItem(src->row(item));
        if (done)
            dst->insertItem(0, item); // newest finished item on top of "Ready"
        else
            dst->addItem(item);// un-checked item goes back to the end of "To Do"
    }
    styleItem(item);
    dst->scrollToItem(item);
    updateSectionLabels();
    saveCurrent();
}

void Tasked::updateSectionLabels() {
    m_todoLabel->setText(QString("<b>To Do</b> (%1)").arg(m_todoList->count()));
    m_readyLabel->setText(QString("<b>Ready</b> (%1)").arg(m_readyList->count()));
}

// Adds a new unchecked item from the line edit at the bottom
void Tasked::addFromInput() {
    const QString text = m_addEdit->text().trimmed();
    if (text.isEmpty())
        return;

    QListWidgetItem *item = addTaskItem(text, false);
    m_addEdit->clear();
    m_todoList->scrollToItem(item);
    updateSectionLabels();
    saveCurrent();
    m_addEdit->setFocus(); // ready for the next item
}

void Tasked::deleteSelectedItems(QListWidget *list) {
    const auto selected = list->selectedItems();
    if (selected.isEmpty())
        return;
    {
        QSignalBlocker blocker(list);
        for (QListWidgetItem *item : selected)
            delete item;
    }
    updateSectionLabels();
    saveCurrent();
}

// Switching modes

// Checklist -> raw markdown editor with preview
void Tasked::showTextMode() {
    saveCurrent(); // make sure the file matches the rows

    ui->textEditor->setPlainText(checklistToMarkdown());
    ui->textEditor->document()->clearUndoRedoStacks(); // no undoing back past the loaded text
    ui->textEditor->moveCursor(QTextCursor::End);

    m_modeAction->setText("Checklist view");
    m_fmtToolbar->setVisible(true);
    ui->editMenu->menuAction()->setVisible(true);
    m_stack->setCurrentIndex(2);
    setWindowTitle(QFileInfo(m_currentPath).completeBaseName());
    ui->textEditor->setFocus();
}

// Raw markdown editor -> checklist
void Tasked::showChecklistMode() {
    saveCurrent(); // writes the editor text to the file

    loadChecklist(ui->textEditor->toPlainText());

    m_modeAction->setText("Edit as text");
    m_fmtToolbar->setVisible(false);
    ui->editMenu->menuAction()->setVisible(false);
    m_stack->setCurrentIndex(1);
    setWindowTitle(QFileInfo(m_currentPath).completeBaseName());
    m_addEdit->setFocus();
}

// Text editor helpers

// This section was helped by Claude AI
// This bolds the highlighted text, 'word' to '**word**'
// With no highlight, puts a placeholder and highlights it so the user can type over it.
void Tasked::wrapSelection(const QString &left, const QString &right, const QString &placeholder) {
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
void Tasked::prefixLines(const QString &prefix) {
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