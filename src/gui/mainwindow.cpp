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
#include <QGraphicsLineItem>
#include <QGraphicsRectItem>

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
        numberText->setPos(x - bounds.center().x(), y - bounds.center().y());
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
    drawStreets();
    double extent = radius + nodeRadius + 45;
    if (extent < 200)
        extent = 200;
    scene->setSceneRect(-extent , -extent , extent * 2 , extent * 2);
    ui -> graphView -> fitInView(scene->sceneRect() , Qt::KeepAspectRatio);
}

MainWindow::DrawnNode* MainWindow::findDrawnNode(int number)
{
    DynamicList<DrawnNode>::Item* current = drawnNodes.head();
    while(current != nullptr)
    {
        if (current->value.number == number)
            return &current->value;
        current = current->next;
    }
    return nullptr;
}

void MainWindow::drawStreets()
{
    DynamicList<Street> streets;
    commands_->edges(streets);
    DynamicList<Street>::Item* current = streets.head();
    while(current != nullptr)
    {
        Street street = current->value;
        DrawnNode* from = findDrawnNode(street.u);
        DrawnNode* to = findDrawnNode(street.v);
        if (from!=nullptr && to!=nullptr)
        {
            QPen pen(QColor(166 , 145 , 124));
            pen.setWidthF(2.5);
            if (street.closed)
            {
                pen.setColor(QColor(184 , 88 , 80));
                pen.setStyle(Qt::DashLine);
            }
            QGraphicsLineItem* line = scene -> addLine(from->x , from->y , to->x , to->y , pen);
            line->setZValue(-2);
            double labelX = from->x + (to->x - from->x)*0.45;
            double labelY = from->y + (to->y - from->y)*0.45;
            QFont weightFont("Segoe UI");
            weightFont.setPixelSize(14);
            weightFont.setBold(true);
            QPainterPath weightPath;
            weightPath.addText(0 , 0 , weightFont , QString::number(street.cost));
            QRectF bounds = weightPath.boundingRect();
            QGraphicsRectItem* background = scene->addRect(labelX - bounds.width() / 2 - 5, labelY - bounds.height() / 2 - 4, bounds.width() + 10, bounds.height() + 8, QPen(Qt::NoPen), QBrush(Qt::white)
            );
            background->setZValue(-1);
            QGraphicsPathItem* weightText = scene->addPath(weightPath, QPen(Qt::NoPen), QBrush(pen.color()));
            weightText->setPos(labelX - bounds.center().x(), labelY - bounds.center().y());
            weightText->setZValue(0);
        }
        current = current->next;
    }
}