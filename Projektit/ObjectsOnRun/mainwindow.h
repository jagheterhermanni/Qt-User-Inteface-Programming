#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QLineEdit;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    QLineEdit *txtKentta;
    QLineEdit *txtKentta2;
    QPushButton *btnPaivita;

};
#endif // MAINWINDOW_H
