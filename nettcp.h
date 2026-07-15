#pragma once

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

#include "enumTypes.h"

class AppController;
class NetTcp : public QObject
{
    Q_OBJECT
public:
    explicit NetTcp(QObject* parent = nullptr, AppController* controller = nullptr);

    void hostNet(const QString roomName, QString hosterName);   // 建立服务端房间
    void joinNet(QString ip, int port, QString serName);     // 以客户端加入

    void resetNetwork();// 重置TCP(server和socket)
    QByteArray packMessage(MessageType cmd, QByteArray data);   // 把信息打包

    void writeMessage(MessageType cmd, QByteArray message);     // 发送信息

private:


    void processBuffer();   // 处理接收到的消息并执行对应操作
    void attachSocket();    // 为socket建立必要的连接


    // 数据消息 [协议头魔数 2字节][长度 2字节]   [命令标志 1字节][数据 n字节]
    static constexpr quint16 PROTOCOL_HEADER = 0x0011;    // 协议头魔数
    static constexpr int HRADER_SIZE = 4;                 // 协议头大小(魔数 + 数据长度)

    QTcpServer* server_ = nullptr;
    QTcpSocket* socket_ = nullptr;
    QByteArray recvBuffer_;     // 缓存区

    AppController* controller_;
};


