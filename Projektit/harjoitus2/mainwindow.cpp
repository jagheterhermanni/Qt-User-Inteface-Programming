#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->rmList, &QCommandLinkButton::clicked, this, &MainWindow::onRmListClicked);
    connect(ui->addList, &QCommandLinkButton::clicked, this, &MainWindow::onAddListClicked);
    connect(ui->speakers, &QRadioButton::toggled, this, &MainWindow::onSpeakersToggled);
    connect(ui->headphones, &QRadioButton::toggled, this, &MainWindow::onHeadphonesToggled);
    connect(ui->volumeOnOff, &QCheckBox::clicked, this, &MainWindow::onVolumeOnOffClicked);
    connect(ui->outputVolumeSlider, &QSlider::valueChanged, this, &MainWindow::onOutputVolumeSliderValueChanged);
    connect(ui->outputVolumeSlider, &QSlider::valueChanged, ui->progressBar, &QProgressBar::setValue);
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onPushButtonClicked);

    connect(ui->calendarWidget, &QCalendarWidget::clicked, this, [this](const QDate &pvm) {
        ui->dateInt->setText(pvm.toString("dddd d. MMMM yyyy"));
    });
    ui->calendarWidget->setSelectedDate(QDate(2026, 12, 24));
    ui->calendarWidget->setSelectedDate(QDate::currentDate());
    ui->calendarWidget->setFirstDayOfWeek(Qt::Monday);
    ui->calendarWidget->setVerticalHeaderFormat(QCalendarWidget::ISOWeekNumbers);
    ui->calendarWidget->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    ui->calendarWidget->setGridVisible(true);
    ui->calendarWidget->setNavigationBarVisible(true);
    QTextCharFormat viikonloppu;
    viikonloppu.setForeground(Qt::red);
    ui->calendarWidget->setWeekdayTextFormat(Qt::Saturday, viikonloppu);
    ui->calendarWidget->setWeekdayTextFormat(Qt::Sunday, viikonloppu);

    ui->lcdNumber->setDigitCount(4);
    ui->lcdNumber->setSmallDecimalPoint(true);
    connect(ui->dial, &QDial::valueChanged, this, [this](int arvo) {
        ui->lcdNumber->display(arvo / 10.0);
    });
    ui->lcdNumber->display(ui->dial->value() / 10.0);

    connect(ui->listEdit, &QLineEdit::returnPressed, ui->pushButton, &QPushButton::click);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::onPushButtonClicked() {
    QDate paiva = ui->calendarWidget->selectedDate();
    QString teksti = paiva.toString("dd.MM.yyyy");
    bool valittu = ui->volumeOnOff->isChecked();
    int volumeInt = ui->outputVolumeSlider->value();

    QString oletusvalinta;
    if (ui->headphones->isChecked())
        oletusvalinta = "Kuulokkeet";
    else if (ui->speakers->isChecked())
        oletusvalinta = "Kaiuttimet";
    else
        oletusvalinta = "ei valittu";

    QString summaus;
    summaus += "Äänet: " + QString(valittu ? "Päällä" : "Pois päältä") + "\n";
    summaus += "Oletuslaite: " + oletusvalinta + "\n";
    summaus += "Äänenvoimakkuus: " + QString::number(volumeInt) + "\n";
    summaus += "Päivämäärä: " + ui->calendarWidget->selectedDate().toString("dd.MM.yyyy") + "\n";

    double dialinArvo = ui->dial->value() / 10.0;
    summaus += "Dialin arvo: " + QString::number(dialinArvo, 'f', 1) + "\n";

    ui->textEdit->setPlainText(summaus);
}

void MainWindow::onHeadphonesToggled(bool checked){}
void MainWindow::onSpeakersToggled(bool checked){}

void MainWindow::onOutputVolumeSliderValueChanged(int value) {
    ui->volumeInt->setText(QString::number(value));}

void MainWindow::onVolumeOnOffClicked(){}

void MainWindow::onAddListClicked() {
    QString teksti = ui->listEdit->text().trimmed();
    if (teksti.isEmpty())
        return;
    ui->listWidget->addItem(teksti);
    ui->listEdit->clear();
    ui->listEdit->setFocus();
}


void MainWindow::onRmListClicked() {
    delete ui->listWidget->takeItem(ui->listWidget->currentRow());
}

