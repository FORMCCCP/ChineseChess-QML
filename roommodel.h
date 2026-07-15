#pragma once

#include <QAbstractListModel>
#include <QVector>

struct Room{
    QString id;             // 房间id, 唯一性(由 ip:port 组成)
    QString name;           // 房间名
    QString ip;             // 房间ip
    quint16 port = 0;       // 房间端口
    qint64 lastSeenMs = 0;  // 上次显示时间
    QString hosterName;     // 建房玩家名
};

class RoomModel : public QAbstractListModel
{
    Q_OBJECT
public:
    explicit RoomModel(QObject* parent = nullptr);

    // 自定义角色枚举
    enum Role{
        RoomNameRole = Qt::UserRole + 1,    // 房间名
        IpRole,                             // ip地址
        PortRole,                           // 端口
        PointTextRole,                      // 文字显示
    };

    // 这两个是QAbstractListModel类的必要的纯虚函数
    int rowCount(const QModelIndex& parent = QModelIndex()) const override; // 返回列表的总行数
    QVariant data(const QModelIndex& index, int role) const override;       // 返回每行的数据

    // 也是QAbstractListModel类的虚函数，但不是纯虚函数
    QHash<int, QByteArray> roleNames() const override; // 用于在 QML 中通过名称访问自定义数据角色的哈希映射表


    void updateRooms(QString& id, QString& roomName, QString& ip, quint16 port, qint64 lastSeenMs, QString& hosterName);// 更新房间列表(增添新房间或更新房间信息)
    void removeExpired(qint64 expireBeforeMs);  // 清除超过这个时间戳的房间
    void clear();   // 清空所有房间条目

    QString ipAt(int row);  // 根据行返回对应ip
    int portAt(int row);    // 根据行返回对于端口

private:
    int indexFromId(QString& id);   // 根据id返回对应索引

    QVector<Room> rooms_; // 房间信息
};
