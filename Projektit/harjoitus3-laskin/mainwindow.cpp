#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox> //Used for displaying the info text

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);
    connect(ui->toolButton, &QToolButton::clicked, this, &MainWindow::onToolButtonClicked);

    ui->lineEdit->setText("0"); // sets 0 to the display at start

    QPushButton *digits[10] = { // sets number buttons into array to avoid writing multiple identical lines
        ui->zeroBtn, ui->oneBtn, ui->twoBtn, ui->threeBtn, ui->fourBtn, ui->fiveBtn, ui->sixBtn, ui->sevenBtn, ui->eightBtn, ui->nineBtn
    };

    for (auto *b : digits)
        connect(b, &QPushButton::clicked, this, &MainWindow::digitPressed);

    // buttons for dividing, subtraction, multiplying, and addition
    for (auto *b : {ui->additionBtn, ui->subtractionBtn, ui->multiplyBtn, ui->divideBtn})
        connect(b, &QPushButton::clicked, this, &MainWindow::operatorPressed);

    // simple single-purpose buttons
    connect(ui->equalsBtn, &QPushButton::clicked, this, &MainWindow::equalsPressed);
    connect(ui->clearBtn, &QPushButton::clicked, this, &MainWindow::clearPressed);
    connect(ui->decimalPointBtn, &QPushButton::clicked, this, &MainWindow::pointPressed);
    connect(ui->backSpace, &QPushButton::clicked, this, &MainWindow::backSpacePressed);

    //Stylesheet for qustomizing the visuals a bit more
    setStyleSheet(R"(
    QMainWindow {
        background-color: #ADADAD;
    }

    /* Display */
    QLineEdit {
        background-color: #181825;
        color: #cdd6f4;
        border: none;
        border-radius: 6px;
        padding: 12px;
        font-size: 18px;
    }

    /* All buttons (number buttons use this: darker grey) */
    QPushButton {
        background-color: #6e6e6e;
        color: white;
        border: none;
        border-radius: 6px;
        font-size: 18px;
        min-height: 40px;
    }
    QPushButton:hover   { background-color: #808080; }
    QPushButton:pressed { background-color: #5a5a5a; }

    /* Operators: black with white text */
    QPushButton#additionBtn, QPushButton#subtractionBtn,
    QPushButton#multiplyBtn, QPushButton#divideBtn {
        background-color: black;
        color: white;
    }
    QPushButton#additionBtn:hover, QPushButton#subtractionBtn:hover,
    QPushButton#multiplyBtn:hover, QPushButton#divideBtn:hover {
        background-color: #333333;
    }

    /* Equals: blue */
    QPushButton#equalsBtn {
        background-color: #2f80ed;
        color: white;
    }
    QPushButton#equalsBtn:hover { background-color: #5599f2; }

    /* Backspace: yellow */
    QPushButton#backSpace {
        background-color: #f2c94c;
        color: black;
    }
    QPushButton#backSpace:hover { background-color: #f5d676; }

    /* Clear: red */
    QPushButton#clearBtn {
        background-color: #eb4d4b;
        color: white;
    }
    QPushButton#clearBtn:hover { background-color: #f06d6b; }
    )");
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::updateLineEdit() {
    ui->lineEdit->setText(history + (waitingForSecond ? "": current));
}

void MainWindow::digitPressed() {
    auto *button = qobject_cast<QPushButton *>(sender());

    if (waitingForSecond || current=="0") {
        current=button->text();
        waitingForSecond=false;
    } else {
        current += button->text();
    }
    updateLineEdit();
}

void MainWindow::pointPressed() {
    if (waitingForSecond) {
        current = "0.";
        waitingForSecond=false;
    } else if (!current.contains(".")) {
        current += ".";
    }
    updateLineEdit();
}

void MainWindow::operatorPressed() {
    auto *button = qobject_cast<QPushButton*>(sender());
    QString op = button->text();

    if (waitingForSecond && !pendingOp.isEmpty()) {
        history.chop(3);
        history += " " + op + " ";
        pendingOp = op;
        updateLineEdit();
        return;
    }
    double value = current.toDouble();
    if (pendingOp.isEmpty()) {
        firstOperand = value;
    } else {
        bool ok;
        firstOperand = calculate(firstOperand, value, pendingOp, ok);
        if (!ok) {
            ui->lineEdit->setText("Virhe, iso virhe!");
            history.clear();
            current = "0";
            pendingOp.clear();
            waitingForSecond = true;
            return;
        }
    }
    pendingOp = button->text();
    history += current + " " + pendingOp + " ";
    waitingForSecond=true;
    updateLineEdit();
}

void MainWindow::equalsPressed() {
    if (pendingOp.isEmpty() || waitingForSecond)
        return;

    bool ok;
    double result = calculate(firstOperand, current.toDouble(), pendingOp, ok);

    if (!ok) {
        ui->lineEdit->setText("Virhe, iso virhe!");
        history.clear();
        current = "0";
        pendingOp.clear();
        waitingForSecond = true;
        return;
    }

    ui->lineEdit->setText(history + current + " = " + QString::number(result));
    current = QString::number(result);
    history.clear();
    pendingOp.clear();
    waitingForSecond = true;
}

void MainWindow::clearPressed() {
    history.clear();
    current = "0";
    firstOperand=0;
    pendingOp.clear();
    waitingForSecond=false;
    updateLineEdit();
}

void MainWindow::backSpacePressed() {
    if (waitingForSecond) return;
    current.chop(1);
    if (current.isEmpty() || current == "-")
        current = "0";
    updateLineEdit();
}

double MainWindow::calculate(double a, double b, const QString &op, bool &ok) {
    ok = true;
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "x") return a * b;
    if (op == "/") {
        if (b==0) {
            ok = false;
            return 0;
        }
        return a / b;
    }
    return b;
}

//Button for displaying the Info window
void MainWindow::onToolButtonClicked()
{
    QMessageBox box(this);
    box.setWindowTitle("Tietoa Laskimesta");
    box.setIcon(QMessageBox::Information);
    box.setText(
        "Perusversio, joka kykenee käsittelemään ja näyttämään useamman operaattorin laskun.\n"
        "'Clear' tyhjentää näytön, ja 'Backspace' poistaa viimeisimmän merkin.\n"
        "Desimaalipiste on myös lisätty."
        );
    box.addButton("Palaa laskimeen", QMessageBox::AcceptRole);
    box.exec();
}

