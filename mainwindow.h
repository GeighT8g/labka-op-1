#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QComboBox>
#include "logic.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onConvertClicked();
    void onSwapClicked();

private:
    Ui::MainWindow *ui;
    AppContext *context;

    void setupConnections();
    void fillBaseCombo(QComboBox *combo);
    void displayResult(const QString &result);
    void displayError(const QString &errorMessage);
    void clearError();
    void updateUiFromContext();

    NumberBase selectedSourceBase() const;
    NumberBase selectedTargetBase() const;
    int comboIndexForBase(NumberBase base) const;
};

#endif // MAINWINDOW_H
