#include "mainwindow.h"
#include "entrypoint.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

const char * const BASE_DISPLAY_NAMES[] = {
    "Десятичная (10)",
    "Двоичная (2)",
    "Шестнадцатеричная (16)"
};

const NumberBase BASE_VALUES[] = {
    BASE_DECIMAL,
    BASE_BINARY,
    BASE_HEX
};

const int BASES_COUNT = (int)(sizeof(BASE_VALUES) / sizeof(BASE_VALUES[0]));

int MainWindow::comboIndexForBase(NumberBase base) const {
    int found = 0;
    for (int i = 0; i < BASES_COUNT; i++) {
        if (BASE_VALUES[i] == base) {
            found = i;
        }
    }
    return found;
}

NumberBase MainWindow::selectedSourceBase() const {
    return BASE_VALUES[ui->comboBox->currentIndex()];
}

NumberBase MainWindow::selectedTargetBase() const {
    return BASE_VALUES[ui->comboBox_2->currentIndex()];
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , context(createContext())
{
    if (context == NULL) {
        QMessageBox::critical(this, "Ошибка",
            QString::fromUtf8(getErrorDescription(ERROR_MEMORY_ALLOC, BASE_DECIMAL)));
    } else {
        ui->setupUi(this);
        fillBaseCombo(ui->comboBox);
        fillBaseCombo(ui->comboBox_2);
        ui->comboBox_2->setCurrentIndex(1);
        ui->lineEdit_2->setReadOnly(true);
        ui->label->setStyleSheet("color: red; font-weight: bold;");
        ui->label->setText("");
        setupConnections();
    }
}

MainWindow::~MainWindow() {
    freeContext(context);
    delete ui;
}

void MainWindow::fillBaseCombo(QComboBox *combo) {
    combo->clear();
    for (int i = 0; i < BASES_COUNT; i++) {
        combo->addItem(QString::fromUtf8(BASE_DISPLAY_NAMES[i]));
    }
}

void MainWindow::setupConnections() {
    connect(ui->pushButton_2, &QPushButton::clicked,
        this, &MainWindow::onConvertClicked);
    connect(ui->pushButton, &QPushButton::clicked,
        this, &MainWindow::onSwapClicked);
}

void MainWindow::displayResult(const QString &result) {
    ui->lineEdit_2->setText(result);
    clearError();
}

void MainWindow::displayError(const QString &errorMessage) {
    ui->label->setText(errorMessage);
    ui->lineEdit_2->clear();
}

void MainWindow::clearError() {
    ui->label->clear();
}

void MainWindow::updateUiFromContext() {
    ui->comboBox->setCurrentIndex(comboIndexForBase(context->sourceBase));
    ui->comboBox_2->setCurrentIndex(comboIndexForBase(context->targetBase));
    QString newInput = (context->inputValue != NULL)
                           ? QString::fromUtf8(context->inputValue) : "";
    ui->lineEdit->setText(newInput);
    ui->lineEdit_2->clear();
    clearError();
}

void MainWindow::onConvertClicked() {
    int setResult = setContextInput(context,
                                    ui->lineEdit->text().toUtf8().constData());
    if (setResult != 0) {
        displayError(QString::fromUtf8(
            getErrorDescription(ERROR_MEMORY_ALLOC, BASE_DECIMAL)));
    } else {
        context->sourceBase = selectedSourceBase();
        context->targetBase = selectedTargetBase();
        processConversion(context);
        if (context->errorCode == ERROR_NONE) {
            displayResult(QString::fromUtf8(context->outputValue));
        } else {
            displayError(QString::fromUtf8(context->errorMessage));
        }
    }
}

void MainWindow::onSwapClicked() {
    setContextInput(context, ui->lineEdit->text().toUtf8().constData());
    context->sourceBase = selectedSourceBase();
    context->targetBase = selectedTargetBase();
    swapContextBases(context);
    updateUiFromContext();
}
