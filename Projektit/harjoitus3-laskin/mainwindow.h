#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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

private slots:
    void digitPressed();
    void operatorPressed();
    void equalsPressed();
    void clearPressed();
    void pointPressed();
    void backSpacePressed();

    void onToolButtonClicked();

private:
    void updateLineEdit(); // update the lineEdit/display
    QString history;
    QString current="0";
    Ui::MainWindow *ui;
    double firstOperand = 0;
    QString pendingOp;
    bool waitingForSecond = false;
    double calculate(double a, double b, const QString &op, bool &ok);
    bool ok;
};
#endif // MAINWINDOW_H
