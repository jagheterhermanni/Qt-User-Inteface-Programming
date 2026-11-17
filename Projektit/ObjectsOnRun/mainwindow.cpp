#include "mainwindow.h"
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    txtKentta = new QLineEdit(this);
    txtKentta2 = new QLineEdit(this);
    btnPaivita = new QPushButton("Päivitä", this);

    QGridLayout *layout = new QGridLayout(central);
    resize(400, 200);
    layout -> addWidget(btnPaivita, 0, 0);
    layout -> addWidget(txtKentta, 1, 0);
    layout -> addWidget(txtKentta2, 1, 1);

    btnPaivita -> setFixedSize(150, 30);
    //btnPaivita -> move(10, 10);

    connect(btnPaivita, &QPushButton::clicked, this, [this]() {
        txtKentta -> setText("uusi teksti");
    });

    setWindowTitle("Qt-esimerkki");
}

MainWindow::~MainWindow() = default;
