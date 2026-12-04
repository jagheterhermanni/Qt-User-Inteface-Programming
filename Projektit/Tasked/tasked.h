#ifndef TASKED_H
#define TASKED_H

#include <QMainWindow>
#include <QString>
#include <QStringList>

class QStackedWidget;
class QListWidget;
class QListWidgetItem;
class QToolBar;
class QLineEdit;
class QLabel;
class QAction;
class QCloseEvent;

QT_BEGIN_NAMESPACE
namespace Ui {
class Tasked;
}
QT_END_NAMESPACE

class Tasked : public QMainWindow
{
    Q_OBJECT

public:
    explicit Tasked(QWidget *parent = nullptr);
    ~Tasked() override;

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    Ui::Tasked *ui;

    // Text editor helpers (used in "Edit as text" mode)
    void wrapSelection(const QString &left, const QString &right, const QString &placeholder);
    void prefixLines(const QString &prefix);

    // Pages in the stacked widget:
    // 0 = home (all lists), 1 = checklist view (To Do + Ready), 2 = text editor + preview
    QStackedWidget *m_stack = nullptr;
    QListWidget    *m_listWidget = nullptr;   // home view: all lists
    QListWidget    *m_todoList = nullptr;     // checklist view: unchecked items
    QListWidget    *m_readyList = nullptr;    // checklist view: checked items
    QLabel         *m_todoLabel = nullptr;
    QLabel         *m_readyLabel = nullptr;
    QLineEdit      *m_addEdit = nullptr;      // "add item" field
    QToolBar       *m_navToolbar = nullptr;   // "<- Lists" + mode switch
    QToolBar       *m_fmtToolbar = nullptr;   // markdown formatting (text mode only)
    QAction        *m_modeAction = nullptr;   // "Edit as text" / "Checklist view"
    QString         m_currentPath;
    QStringList     m_extraLines;             // headings/notes of the open list, kept as they are

    // Lists / files
    static QString listsDir();
    void refreshLists();
    void onNewList();
    void openList(const QString &path);
    void showHome();
    bool saveCurrent();

    // Checklist view
    void setupTaskList(QListWidget *list);
    void loadChecklist(const QString &markdown);
    QString checklistToMarkdown() const;
    QListWidgetItem *addTaskItem(const QString &text, bool checked, const QString &indent = QString());
    void styleItem(QListWidgetItem *item);
    void moveToSection(QListWidgetItem *item);
    void updateSectionLabels();
    void addFromInput();
    void deleteSelectedItems(QListWidget *list);

    // Switching between checklist and text mode
    void showChecklistMode();
    void showTextMode();

private slots:
    void showInfo();
};
#endif // TASKED_H
