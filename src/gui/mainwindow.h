#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "Commands.hpp"
#include <QGraphicsScene>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:

private:
    Ui::MainWindow *ui;
    void onLoadMapButtonClicked();
    void onExecuteButtonClicked();
    Commands* commands_ = nullptr;
    QGraphicsScene* scene;
    void drawGraph();
    struct DrawnNode
    {
        int number;
        double x;
        double y;
        QGraphicsEllipseItem* circle ;
    };
    DynamicList<DrawnNode> drawnNodes;
    DrawnNode* findDrawnNode(int number);
    void drawStreets();
};
#endif // MAINWINDOW_H
