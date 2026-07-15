#include "roomdiscovery.h"
#include "roommodel.h"
#include <QNetworkInterface>
#include <QDebug>

RoomDiscovery::RoomDiscovery(QObject *parent)
: QUdpSocket(parent), m_model(nullptr), m_isDiscovering(false), m_port(8888)
{
    // 绑定到任意端口，接收广播
    bind(QHostAddress::Any, m_port, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint);
    connect(this, &QUdpSocket::readyRead, this, &RoomDiscovery::processPendingDatagrams);
}

RoomDiscovery::~RoomDiscovery() { close(); }

void RoomDiscovery::setRoomModel(RoomModel *model)
{
    m_model = model;
}

void RoomDiscovery::startDiscovery()
{
    if (m_isDiscovering) return;
    m_isDiscovering = true;
    emit discoveryStarted();

    // 发送广播消息（可以包含本机信息）
    QByteArray data = "DISCOVER_CHESS_ROOM";
    // 广播到子网广播地址（或 255.255.255.255）
    QHostAddress broadcast = QHostAddress::Broadcast;
    // 也可以遍历所有网络接口发送
    for (const QNetworkInterface &iface : QNetworkInterface::allInterfaces()) {
        if (iface.flags().testFlag(QNetworkInterface::CanBroadcast)) {
            for (const QNetworkAddressEntry &entry : iface.addressEntries()) {
                if (entry.broadcast().isValid()) {
                    writeDatagram(data, entry.broadcast(), m_port);
                }
            }
        }
    }
    qDebug() << "Broadcast sent on port" << m_port;
}

void RoomDiscovery::stopDiscovery()
{
    m_isDiscovering = false;
    emit discoveryStopped();
}

void RoomDiscovery::processPendingDatagrams()
{
    while (hasPendingDatagrams()) {
        QByteArray datagram;
        datagram.resize(pendingDatagramSize());
        QHostAddress sender;
        quint16 senderPort;
        readDatagram(datagram.data(), datagram.size(), &sender, &senderPort);

        // 解析数据（假设格式：房间名|玩家数|最大玩家数）
        QString msg = QString::fromUtf8(datagram);
        if (msg.startsWith("ROOM_INFO:")) {
            QStringList parts = msg.mid(10).split('|');
            if (parts.size() >= 3) {
                QString roomName = parts[0];
                int current = parts[1].toInt();
                int max = parts[2].toInt();
                if (m_model) {
                    // 更新模型（新增或更新）
                    m_model->addOrUpdateRoom(roomName, sender.toString(), current, max);
                }
            }
        }
    }
}

#ifndef ROOMMODEL_H
#define ROOMMODEL_H

#include <QAbstractListModel>
#include <QVector>
#include <QString>

struct RoomInfo {
    QString name;
    QString hostAddress;
    int currentPlayers;
    int maxPlayers;
};

class RoomModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        HostRole,
        CurrentRole,
        MaxRole
    };

    explicit RoomModel(QObject *parent = nullptr);

    // 必须实现的虚函数
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    // 供 RoomDiscovery 调用的方法
    void addOrUpdateRoom(const QString &name, const QString &host, int current, int max);
    void clear();

private:
    QVector<RoomInfo> m_rooms;
};

#endif // ROOMMODEL_H


