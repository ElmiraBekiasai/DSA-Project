#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <sstream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->executeButton, &QPushButton::clicked, this, &MainWindow::onExecuteButtonClicked);
    connect(ui->loadMapButton, &QPushButton::clicked, this, &MainWindow::onLoadMapButtonClicked);
}

MainWindow::~MainWindow()
{
    delete commands_;
    delete ui;
}

void MainWindow::onLoadMapButtonClicked()
{
    std::string text = ui->mapInput->toPlainText().toStdString();
    std::istringstream input(text);
    Commands* candidate = new Commands;
    std::string error;
    bool  loaded = candidate->loadMap(input , error);
    if(!loaded)
    {
        ui->outputHistory->appendPlainText(QString::fromStdString(error));
        delete candidate;
        return;
    }
    delete commands_;
    commands_ = candidate;
    ui->outputHistory->appendPlainText("Map loaded successfully");
    ui->resultLabel->setText("-");
}


void MainWindow::onExecuteButtonClicked()
{

}

