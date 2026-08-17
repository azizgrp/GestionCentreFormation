#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "ui/stagiairewidget.h"

#include <QTabWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Gestion Centre de Formation");

    auto *tabs = new QTabWidget(ui->centralwidget);
    tabs->addTab(new StagiaireWidget(tabs), "Stagiaires");
    tabs->addTab(new QWidget(tabs), "Module 2 (à choisir)");

    auto *layout = new QVBoxLayout(ui->centralwidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(tabs);
}

MainWindow::~MainWindow()
{
    delete ui;
}
