#include "nettcp.h"
#include <QRandomGenerator>

NetTcp::NetTcp(QObject* parent, AppController* controller)
    : QObject(parent)
    , controller_(controller)
{
}

void NetTcp::hostNet(const QString roomName){
    // 当玩家创建房间时调用该函数

    server_ = new QTcpServer(this);

    connect(server_, &QTcpServer::newConnection, this, [this](){
        // 接受连接
        if(socket_) {
            // 只接受一次连接
            QTcpSocket* newSocket = server_->nextPendingConnection();
            newSocket->disconnectFromHost();
            newSocket->deleteLater();
            return;
        }

        socket_ = server_->nextPendingConnection();
        attachSocket(); // 连接套接字

        QByteArray initPacket;
        initPacket.reserve(1);
        initPacket.append(QRandomGenerator::global()->bounded(2));  // 双方红黑阵营为随机
        writeMessage(CHESS_INIT, initPacket);   // 将初始化消息传给对方
        controller->game()->startNetworkGame(initPacket[0] == 1);   // 初始化己方棋盘

        controller->setConnectionText(QString());
        controller->roomDiscovery()->stopHosting(); // 停止广播
    });

    if(!server_->listen(QHostAddress::Any, 0)){
        // 启动是否成功
        controller->showDialog(QString("服务端启动失败"), true, false, InfoDialog);
        resetNetwork();
        return;
    }

    controller->roomDiscovery()->startHosting(roomName, server_->serverPort()); // 开始广播自己的房间

    controller->setConnectionText(QString("等待连接...\n房间名: %1\n端口: %2").arg(roomName).arg(server_->serverPort()));    // 设置游戏页面的文字
}

void NetTcp::joinNet(QString ip, int port){
    // 加入房间
    socket_ = new QTcpSocket(this);

    connect(socket_, &QTcpSocket::connected, this, [this](){
        controller->enterNet();

        disconnect(socket_, &QTcpSocket::disconnected, this, nullptr);
        attachSocket();
    });

    socket_->connectToHost(ip, static_cast<quint16>(port));
}

QByteArray NetTcp::packMessage(MessageType cmd, QByteArray data){
    // 封包
    QByteArray packet;
    QDataStream stream(&packet, QIODevice::WriteOnly);

    stream << PROTOCOL_HEADER;
    quint16 totalLen = 1 + data.size(); // cmd + data的总长度
    stream << totalLen;

    stream << static_cast<quint8>(cmd);
    if(!data.isEmpty()){
        stream.writeRawData(data.constData(), data.size());
    }

    return packet;
}

void NetTcp::attachSocket(){
    // 绑定套接字
    if(!socket_) return;

    connect(socket_, &QTcpSocket::readyRead, this, [this](){
        // 数据传输
        recvBuffer_.append(socket_->readAll());
        processBuffer();
    });

    connect(socket_, &QTcpSocket::disconnected, this, [this](){
        // 断开连接处理
        if(controller->game()->gameOver()) return;
        controller->showDialog(QString("对方已断开连接"), true, false, DisConnectDialog);
        resetNetwork();
    });
}

void NetTcp::writeMessage(MessageType cmd, QByteArray message){
    // 发送消息
    if(socket_){
        socket_->write(packMessage(cmd, message));
    }
}

void NetTcp::processBuffer(){
    // 数据处理
    if(recvBuffer_.size() >= HRADER_SIZE){
        QDataStream stream(recvBuffer_);

        quint16 header;
        stream >> header;

        if(header != PROTOCOL_HEADER){
            qDebug()<<"协议有错误";
            recvBuffer_.clear();
            return;
        }

        quint16 msgLen;
        stream >> msgLen;

        if(recvBuffer_.size() < HRADER_SIZE + msgLen){
            return;
        }

        QByteArray messgaeDate = recvBuffer_.mid(HRADER_SIZE, msgLen);
        recvBuffer_.remove(0, HRADER_SIZE + msgLen);

        controller->carryMessage(messgaeDate);
    }
}


void NetTcp::resetNetwork(){
    recvBuffer_.clear();

    if(socket_){
        socket_->disconnect(this);
        socket_->close();
        socket_->deleteLater();
        socket_ = nullptr;
    }

    if(server_){
        server_->close();
        server_->deleteLater();
        server_ = nullptr;
    }
}