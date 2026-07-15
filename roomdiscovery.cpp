#include "roomdiscovery.h"

#include <QDateTime>
#include <QHostInfo>
#include <QByteArray>
#include <QDataStream>
#include <QNetworkDatagram>

#include <QDebug>

RoomDiscovery::RoomDiscovery(QObject* parent)
    : QObject(parent)
    , roomModel_(this)
{
    broadcastTimer_ = new QTimer(this);// 广播定时器
    broadcastTimer_->setInterval(1500);

    clearTimer_ = new QTimer(this);// 清理过期房间定时器
    clearTimer_->setInterval(1500);

    connect(broadcastTimer_, &QTimer::timeout, this, &RoomDiscovery::broadcastRoom);
    connect(clearTimer_, &QTimer::timeout, this, &RoomDiscovery::pruneExpiredRooms);
}

RoomDiscovery::~RoomDiscovery(){
    delete clearTimer_;
    delete broadcastTimer_;
}

QObject* RoomDiscovery::roomListModel(){
    // 提供房间模型
    return &roomModel_;
}


QString RoomDiscovery::roomIpAt(int row){
    // 返回房间ip
    return roomModel_.ipAt(row);
}
int RoomDiscovery::roomPortAt(int row){
    // 返回房间端口
    return roomModel_.portAt(row);
}




void RoomDiscovery::startBrowsing(){
    // 开始监听
    qDebug()<<"开始监听";
    browsing_ = true;
    initSocketBound();  // 绑定UDP套接字，进入监听状态
    if(!clearTimer_->isActive()){
        clearTimer_->start();   // 打开清理计数器
    }
}
void RoomDiscovery::stopBrowsing(){
    // 停止监听
    qDebug()<<"停止监听";
    browsing_ = false;
    roomModel_.clear(); // 清楚房间列表

    clearTimer_->stop();
    closeSocket();  // 关闭UDP套接字
}


void RoomDiscovery::startHosting(QString roomname, quint16 port, QString hosterName){
    // 开始广播
    qDebug()<<"开始广播";
    roomName = roomname;
    roomTcpPort = port;
    hosterNames = hosterName;
    hosting_ = true;

    initSocketBound();
    broadcastRoom();    // 先广播一次
    if(!broadcastTimer_->isActive()){
        broadcastTimer_->start();
    }

}
void RoomDiscovery::stopHosting(){
    // 停止广播
    qDebug()<<"停止广播";
    hosting_ = false;
    roomName.clear();
    roomTcpPort = 0;

    broadcastTimer_->stop();
    closeSocket();
}










void RoomDiscovery::initSocketBound(){
    // 绑定UDP套接字
    if(udpSocket_) return;
    udpSocket_ = new QUdpSocket(this);

    if(!udpSocket_->bind(QHostAddress::AnyIPv4, DiscoveryPort, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint)){
        // 绑定失败
        udpSocket_->deleteLater();
        udpSocket_ = nullptr;
        return;
    }

    // 绑定成功后，连接processDatas函数，用来处理读取到的UDP报
    connect(udpSocket_, &QUdpSocket::readyRead, this, &RoomDiscovery::processDatas);
}

void RoomDiscovery::closeSocket(){
    // 关闭UDP套接字
    if(!udpSocket_ || browsing_ || hosting_) return;
    udpSocket_->close();
    udpSocket_->deleteLater();
    udpSocket_ = nullptr;
}



void RoomDiscovery::broadcastRoom(){
    // 广播
    qDebug()<<"广播一次";
    if(!udpSocket_ || !hosting_) return;

    QByteArray message;
    QDataStream stream(&message, QDataStream::WriteOnly);   // 用于把信息转换成2进制

    // 广播信息的组成： app-CHESS, roomName-房间名，roomPort-端口 playerName-建房玩家姓名
    QVariantMap maps;
    maps["app"] = QString("CHESS");
    maps["roomName"] = roomName;
    maps["roomPort"] = static_cast<int>(roomTcpPort);
    maps["playerName"] = hosterNames;
    stream << maps;

    udpSocket_->writeDatagram(message, QHostAddress::Broadcast, DiscoveryPort); // 广播到当前局域网内
}

void RoomDiscovery::processDatas(){
    // 处理UDP套接字接受到的所有数据包
    if(!udpSocket_) return;

    while(udpSocket_->hasPendingDatagrams()){   // 接受到消息时进入循环

        qDebug()<<"收获新消息";
        QNetworkDatagram datagram = udpSocket_->receiveDatagram();  // 获取接受的消息


        const QByteArray datas = datagram.data();   // 把消息转化成QByteArray类型
        QDataStream stream(datas);  // 把消息从二进制转换回原来的类型

        QVariantMap maps;
        stream >> maps;


        // 检查该消息是否符合规定的消息
        if(maps["app"] != "CHESS") continue;

        int tcpPort = maps["roomPort"].toInt();
        if(tcpPort <= 0 || tcpPort >= 65535) continue;

        QString ip = datagram.senderAddress().toString();
        if(ip.isEmpty()) continue;

        QString name = maps["roomName"].toString();
        QString id = QString("%1:%2").arg(ip).arg(tcpPort);
        QString hosterName = maps["playerName"].toString();

        // 更新房间
        roomModel_.updateRooms(id, name, ip, static_cast<quint16>(tcpPort), QDateTime::currentMSecsSinceEpoch(), hosterName);
    }
}

void RoomDiscovery::pruneExpiredRooms(){
    // 移除过期的房间（当前时间-规定时间）
    roomModel_.removeExpired(QDateTime::currentMSecsSinceEpoch() - ExpireAfterMs);
}