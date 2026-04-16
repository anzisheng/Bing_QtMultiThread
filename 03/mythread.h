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


#endif // MYTHREAD_H
