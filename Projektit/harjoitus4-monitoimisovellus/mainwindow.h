#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
class QToolButton;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    void wrapSelection(const QString &left, const QString &right, const QString &placeholder);
    void prefixLines(const QString &prefix);

    QToolButton *clockButton = nullptr; // digital clock in the toolbar
    void updateClock(); // updates the clock
    void showAnalogClock(); // shows the analog clock

private slots:
    void showInfo();
    void onActionSaveTriggered();
    void onOpenFileTriggered();
    void onNewFileTriggered();
};
#endif // MAINWINDOW_H
