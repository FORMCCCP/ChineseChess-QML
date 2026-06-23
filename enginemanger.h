#pragma once
#include <QObject>
#include <QProcess>

class EngineManger : public QObject
{
    Q_OBJECT
public:
    EngineManger(QObject* parent = nullptr);
    ~EngineManger();

    bool start();
    void stop();
    bool requestBestMove(const QString &fen);   // 请求引擎执行走棋
signals:
    void bestMove(int frow, int fcol, int trow, int tcol);  // 向棋盘对象发送人机走棋的数据

private slots:
    void readOutPut();  // 读取引擎走的步骤，转化为起始交点和落子交点
private:
    void sendCommand(QString command); // 向引擎写指令

    QProcess* process_ = nullptr;
};
