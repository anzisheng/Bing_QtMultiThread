#include "mythread.h"
#include <QDebug>
#include <QElapsedTimer>
#include <QVector>
#include <QRandomGenerator>
#include <QtGlobal>
#include <QTime>
Generate::Generate(QObject *parent)
    : QThread{parent}
{}

void Generate::recvNum(int num)
{
    m_num = num;
}

inline void Generate::run()
{

    qDebug() << "thread address：" <<QThread::currentThread();
    QVector<int> list;
    QElapsedTimer time;
    time.start();
   
    for(int i = 0; i < m_num; i++)
    {
        int value = QRandomGenerator::global()->bounded(100000);
        list.push_back(value %100000);

    }
    int milsec = time.elapsed();
    qDebug() << "generate " << m_num << "number needs time:" <<milsec <<"million seconds";

    emit(sendArray(list));
}
