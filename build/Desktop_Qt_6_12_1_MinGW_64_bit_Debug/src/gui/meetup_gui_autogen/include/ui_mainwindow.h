/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout;
    QLabel *logoLabel;
    QLabel *titleLabel;
    QHBoxLayout *horizontalLayout_5;
    QVBoxLayout *verticalLayout;
    QLabel *label_2;
    QPlainTextEdit *mapInput;
    QPushButton *loadMapButton;
    QLabel *label_4;
    QLineEdit *commandInput;
    QPushButton *executeButton;
    QLabel *label_5;
    QPlainTextEdit *outputHistory;
    QVBoxLayout *verticalLayout_2;
    QGraphicsView *graphView;
    QFrame *bestCafesFrame;
    QVBoxLayout *verticalLayout_4;
    QLabel *bestCafesTitle;
    QLabel *resultLabel;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1029, 711);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        centralwidget->setStyleSheet(QString::fromUtf8("QWidget#centralwidget {\n"
"    background-color: #F4EFE7;\n"
"}\n"
"\n"
"QWidget {\n"
"    font-family: \"Segoe UI\";\n"
"    font-size: 14px;\n"
"    color: #443026;\n"
"}\n"
"\n"
"QLabel {\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPlainTextEdit, QLineEdit, QGraphicsView {\n"
"    background-color: #FFFFFF;\n"
"    border: 1px solid #DED4C8;\n"
"    border-radius: 8px;\n"
"    padding: 8px;\n"
"}\n"
"\n"
"QPushButton {\n"
"    background-color: #82583E;\n"
"    color: white;\n"
"    border: none;\n"
"    border-radius: 8px;\n"
"    padding: 12px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #96694C;\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background-color: #63412D;\n"
"}\n"
"\n"
"QLabel#titleLabel {\n"
"    font-size: 28px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QFrame#bestCafesFrame {\n"
"    background-color: #E1EDE0;\n"
"    border: 1px solid #CDDFCC;\n"
"    border-radius: 12px;\n"
"}\n"
"\n"
"QLabel#bestCafesTitle {\n"
"    background-color: transparen"
                        "t;\n"
"    color: #4B7957;\n"
"    font-size: 14px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QLabel#resultLabel {\n"
"    background-color: transparent;\n"
"    color: #315B3E;\n"
"    font-size: 26px;\n"
"    font-weight: bold;\n"
"}\n"
""));
        verticalLayout_3 = new QVBoxLayout(centralwidget);
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalLayout_3->setContentsMargins(20, 20, 20, 30);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        logoLabel = new QLabel(centralwidget);
        logoLabel->setObjectName("logoLabel");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(logoLabel->sizePolicy().hasHeightForWidth());
        logoLabel->setSizePolicy(sizePolicy);
        logoLabel->setMinimumSize(QSize(40, 40));
        logoLabel->setMaximumSize(QSize(40, 40));
        logoLabel->setPixmap(QPixmap(QString::fromUtf8(":/assets/coffee.png")));
        logoLabel->setScaledContents(true);
        logoLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        horizontalLayout->addWidget(logoLabel);

        titleLabel = new QLabel(centralwidget);
        titleLabel->setObjectName("titleLabel");

        horizontalLayout->addWidget(titleLabel);


        verticalLayout_3->addLayout(horizontalLayout);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");

        verticalLayout->addWidget(label_2);

        mapInput = new QPlainTextEdit(centralwidget);
        mapInput->setObjectName("mapInput");

        verticalLayout->addWidget(mapInput);

        loadMapButton = new QPushButton(centralwidget);
        loadMapButton->setObjectName("loadMapButton");

        verticalLayout->addWidget(loadMapButton);

        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");

        verticalLayout->addWidget(label_4);

        commandInput = new QLineEdit(centralwidget);
        commandInput->setObjectName("commandInput");

        verticalLayout->addWidget(commandInput);

        executeButton = new QPushButton(centralwidget);
        executeButton->setObjectName("executeButton");

        verticalLayout->addWidget(executeButton);

        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");

        verticalLayout->addWidget(label_5);

        outputHistory = new QPlainTextEdit(centralwidget);
        outputHistory->setObjectName("outputHistory");
        outputHistory->setReadOnly(true);

        verticalLayout->addWidget(outputHistory);


        horizontalLayout_5->addLayout(verticalLayout);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        graphView = new QGraphicsView(centralwidget);
        graphView->setObjectName("graphView");

        verticalLayout_2->addWidget(graphView);

        bestCafesFrame = new QFrame(centralwidget);
        bestCafesFrame->setObjectName("bestCafesFrame");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(bestCafesFrame->sizePolicy().hasHeightForWidth());
        bestCafesFrame->setSizePolicy(sizePolicy1);
        bestCafesFrame->setMinimumSize(QSize(0, 90));
        bestCafesFrame->setFrameShape(QFrame::Shape::NoFrame);
        bestCafesFrame->setFrameShadow(QFrame::Shadow::Raised);
        verticalLayout_4 = new QVBoxLayout(bestCafesFrame);
        verticalLayout_4->setSpacing(4);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(15, 12, 15, 12);
        bestCafesTitle = new QLabel(bestCafesFrame);
        bestCafesTitle->setObjectName("bestCafesTitle");

        verticalLayout_4->addWidget(bestCafesTitle);

        resultLabel = new QLabel(bestCafesFrame);
        resultLabel->setObjectName("resultLabel");
        sizePolicy1.setHeightForWidth(resultLabel->sizePolicy().hasHeightForWidth());
        resultLabel->setSizePolicy(sizePolicy1);
        resultLabel->setMinimumSize(QSize(0, 45));
        resultLabel->setWordWrap(true);

        verticalLayout_4->addWidget(resultLabel);


        verticalLayout_2->addWidget(bestCafesFrame);

        verticalLayout_2->setStretch(0, 1);

        horizontalLayout_5->addLayout(verticalLayout_2);

        horizontalLayout_5->setStretch(0, 1);
        horizontalLayout_5->setStretch(1, 2);

        verticalLayout_3->addLayout(horizontalLayout_5);

        verticalLayout_3->setStretch(1, 1);
        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Caf\303\251 for Everyone", nullptr));
        logoLabel->setText(QString());
        titleLabel->setText(QCoreApplication::translate("MainWindow", "Caf\303\251 for Everyone", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Map Input", nullptr));
        loadMapButton->setText(QCoreApplication::translate("MainWindow", "Load Map", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "Command", nullptr));
        executeButton->setText(QCoreApplication::translate("MainWindow", "Execute", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "Output", nullptr));
        bestCafesTitle->setText(QCoreApplication::translate("MainWindow", "Best Caf\303\251s", nullptr));
        resultLabel->setText(QCoreApplication::translate("MainWindow", "-", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
