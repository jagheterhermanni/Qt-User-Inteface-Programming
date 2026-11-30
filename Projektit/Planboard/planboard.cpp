#include "planboard.h"
#include "ui_planboard.h"

planboard::planboard(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::planboard)
{
    ui->setupUi(this);
}

planboard::~planboard()
{
    delete ui;
}
