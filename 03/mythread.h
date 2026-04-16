#ifndef MYTHREAD_H
#include <QElapsedTimer>
#include <QVector>

#define MYTHREAD_H

#include <QThread>
class Generate : public QThread
{
    Q_OBJECT
public:
    explicit Generate(QObject *parent = nullptr);
    void recvNum(int num);
protected:
    void run() override;

private:
    int m_num;
signals:
    void sendArray(QVector<int> num);
};

class BubbleSort: public QThread
{
    Q_OBJECT
public:
    explicit BubbleSort(QObject *parent = nullptr);
    void recvArray(QVector<int>  list);
protected:
    void run() override;

private:
    QVector<int> m_list;
signals:

    void finish(QVector<int> list);
};


class QuickSort: public QThread
{
    Q_OBJECT
public:
    explicit QuickSort(QObject *parent = nullptr);
    void recvArray(QVector<int>  list);
protected:
    void run() override;

private:
    QVector<int> m_list;

signals:
    void finish(QVector<int> num);
};


#endif // MYTHREAD_H
