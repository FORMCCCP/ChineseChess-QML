
#ifndef ROOMDISCOVERY_H
#define ROOMDISCOVERY_H

#include <QUdpSocket>
#include <QObject>
#include <QHostAddress>

class RoomModel; // 前向声明

class RoomDiscovery : public QUdpSocket
{
    Q_OBJECT
public:
    explicit RoomDiscovery(QObject *parent = nullptr);
    ~RoomDiscovery();

    // 开始搜索房间（广播）
    Q_INVOKABLE void startDiscovery();
    // 停止搜索
    Q_INVOKABLE void stopDiscovery();
    // 设置关联的 Model（用于更新房间列表）
    void setRoomModel(RoomModel *model);

signals:
    void discoveryStarted();
    void discoveryStopped();
    void errorOccurred(const QString &msg);

private slots:
    void processPendingDatagrams(); // 接收数据

private:
    RoomModel *m_model;
    bool m_isDiscovering;
    QHostAddress m_broadcastAddr;
    quint16 m_port;
};

#endif // ROOMDISCOVERY_H

