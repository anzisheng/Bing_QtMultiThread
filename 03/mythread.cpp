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

BubbleSort::BubbleSort(QObject* parent):QThread(parent)
{

}

void BubbleSort::recvArray(QVector<int> list)
{
    m_list = list;
}


void BubbleSort::run()
{
    qDebug() << "bubble sort thread address:" << QThread::currentThread();
   // QVector<int> list;
    QElapsedTimer time;
    time.start();
    int temp;
    for (int i = 0; i < m_list.size(); i++)
    {
        for (int j = 0; j < m_list.size() - i - 1; j++)
        {
            temp = m_list[j];
            m_list[j] = m_list[j + 1];
            m_list[j + 1] = temp;
        }
    }

    int milsec = time.elapsed();
    qDebug() << "bubble sort elasped " << milsec << "millison secode";
    emit finish(m_list);
}

 QuickSort::QuickSort(QObject* parent):QThread(parent)
{

}

void QuickSort::recvArray(QVector<int> list)
{
    m_list = list;
}

void QuickSort::run()
{
    qDebug() << "bubble sort thread address:" << QThread::currentThread();
    QVector<int> list;
    QElapsedTimer time;
    time.start();
    int temp;
    for (int i = 0; i < list.size(); i++)
    {
        for (int j = 0; j < list.size() - i - 1; j++)
        {
            temp = m_list[j];
            m_list[j] = m_list[j + 1];
            m_list[j + 1] = temp;
        }
    }

    int milsec = time.elapsed();
    qDebug() << "bubble sort elasped " << milsec << "millison secode";
    emit finish(list);
}
