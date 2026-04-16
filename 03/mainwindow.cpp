#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "mythread.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //创建子线程对象
    Generate* gen = new Generate();
    BubbleSort* bubble = new BubbleSort();

    connect(this, &MainWindow::starting, gen, &Generate::recvNum);

    //启动子线程
    connect(ui->start, &QPushButton::clicked, this, [=]()
        {
            emit starting(10000);
            gen->start();
        });
    connect(gen, &Generate::sendArray, bubble, &BubbleSort::recvArray);
    //接收子线程发出的数据
    connect(gen, &Generate::sendArray, this, [=](QVector<int> list)
        {
            bubble->start();
            for (int i = 0; i < list.size(); i++)
            {
                ui->randomList->addItem(QString::number(list.at(i)));
            }

        });
    connect(bubble, &BubbleSort::finish, this, [=](QVector<int> list) {
        for (int i = 0; i < list.size(); i++)
        {
            ui->bubbleList->addItem(QString::number(list.at(i)));
        }


        });
}

MainWindow::~MainWindow()
{
    delete ui;
}
