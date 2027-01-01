#include "mainwindow.h"
#include <cmath>
#include "ui_mainwindow.h"
#include <sstream>
#include <QGraphicsEllipseItem>
#include <QGraphicsSimpleTextItem>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QFont>
#include <QPainter>
#include <QPainterPath>
#include <QGraphicsPathItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    scene = new QGraphicsScene(this);
    ui->graphView->setScene(scene);
    ui->graphView->setRenderHint(QPainter::Antialiasing);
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
    drawGraph();
}


void MainWindow::onExecuteButtonClicked()
{

}

void MainWindow::drawGraph()
{
    drawnNodes.clear();
    scene->clear();
    if (commands_ == nullptr)
        return;
    DynamicList<int> ids;
    commands_->nodeIds(ids);
    int count = ids.size();
    if (count==0)
        return ;
    double pi = 3.141592653589793;
    double radius = 150;

    int i=0;
    DynamicList<int>::Item* current = ids.head();
    QFont font("Segoe UI");
    font.setPixelSize(20);
    font.setBold(true);
    double nodeRadius = 26;
    DynamicList<int>::Item* item = ids.head();
    while(item != nullptr)
    {
        QPainterPath path;
        path.addText(0 , 0 , font , QString::number(item->value));
        QRectF rect = path.boundingRect();
        double w = rect.width();
        double h = rect.height();
        double requiredRadius = std::sqrt(w*w + h*h)/2 + 8;
        if(requiredRadius > nodeRadius)
            nodeRadius = requiredRadius;
        item = item -> next;
    }
    if (count == 1)
    {
        radius = 1;
    }
    else
    {
        double minRadius = (2*nodeRadius + 24) / (2*std::sin(pi/count));
        if (radius < minRadius)
            radius = minRadius;
    }
    while(current!=nullptr)
    {
        double angle = 2 * pi * i / count - pi / 2;
        double x = radius * std::cos(angle);
        double y = radius * std::sin(angle);
        QGraphicsEllipseItem* circle = scene->addEllipse(x-nodeRadius , y-nodeRadius , nodeRadius*2 , nodeRadius*2 , QPen(Qt::NoPen) , QBrush(QColor(130 , 88 , 62)));
        QPainterPath textPath;
        textPath.addText(0, 0, font, QString::number(current->value));
        QRectF bounds = textPath.boundingRect();
        QGraphicsPathItem *numberText =scene->addPath(textPath,QPen(Qt::NoPen),QBrush(Qt::white));

        numberText->setPos(
            x - bounds.center().x(),
            y - bounds.center().y()
            );
        circle->setZValue(1);
        numberText->setZValue(2);
        DrawnNode currentDrawnNode;
        currentDrawnNode.number = current->value;
        currentDrawnNode.circle = circle;
        currentDrawnNode.x = x;
        currentDrawnNode.y = y;
        drawnNodes.pushBack(currentDrawnNode);
        i++;
        current = current->next;
    }
    double extent = radius + nodeRadius + 45;
    if (extent < 200)
        extent = 200;
    scene->setSceneRect(-extent , -extent , extent * 2 , extent * 2);
    ui -> graphView -> fitInView(scene->sceneRect() , Qt::KeepAspectRatio);
}
