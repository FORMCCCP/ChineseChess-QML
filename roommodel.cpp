#include "roommodel.h"

RoomModel::RoomModel(QObject* parent)
    : QAbstractListModel(parent)
{}

int RoomModel::rowCount(const QModelIndex& parent) const{
    if(parent.isValid()) // 判断该索引是否有效
        return 0;
    return rooms_.size();   // 返回当前房间总数量
}

QVariant RoomModel::data(const QModelIndex& index, int role) const{
    if(!index.isValid() || index.row() < 0 || index.row() >= rooms_.size()) return {};

    const Room& room = rooms_[index.row()];

    // 根据需要的角色，获取该索引对象对应的数据
    switch(role){
    case RoomNameRole:
        return room.name;   // 姓名
    case IpRole:
        return room.ip;     // ip
    case PortRole:
        return static_cast<int>(room.port); // 端口
    case PointTextRole:
        return QString("房主:"+ room.hosterName + " %1:%2").arg(room.ip).arg(room.port); // id描述
    default:
        return {};
    }
}

QHash<int, QByteArray> RoomModel::roleNames() const{
    // 每个角色枚举在QML中的访问的名字
    QHash<int, QByteArray> roles;
    roles[RoomNameRole] = "roomName";
    roles[IpRole] = "ip";
    roles[PortRole] = "port";
    roles[PointTextRole] = "pointText";
    return roles;
}

void RoomModel::updateRooms(QString& id, QString& roomName, QString& ip, quint16 port, qint64 lastSeenMs, QString& hosterName){
    // 更新房间列表
    const int existingIndex = indexFromId(id);  // 根据id查看是否是已有房间，返回-1表示是新房间

    if(existingIndex >= 0){
        // 更新已有房间列表
        Room& room = rooms_[existingIndex];
        room.name = roomName;
        room.ip = ip;
        room.port = port;
        room.lastSeenMs = lastSeenMs;
        room.hosterName = hosterName;

        emit dataChanged(index(existingIndex), index(existingIndex));
        return;
    }

    const int newIndex = rooms_.size();


    // 插入新列表
    beginInsertRows(QModelIndex(), newIndex, newIndex);     // 插入
    rooms_.push_back({id, roomName, ip, port, lastSeenMs, hosterName});
    endInsertRows();

}

void RoomModel::removeExpired(qint64 expireBeforeMs){
    // 清除过期房间
    for(int i = rooms_.size() - 1; i>=0; --i){
        // 时间戳小于expireBeforeMs(当前时间 - 规定时间)，说明该房间已经没有继续广播，可以删除
        if(rooms_[i].lastSeenMs >= expireBeforeMs) continue;

        beginRemoveRows(QModelIndex(), i, i);   // 移除
        rooms_.removeAt(i);
        endRemoveRows();
    }
}

void RoomModel::clear(){
    // 清空房间列表
    if(rooms_.isEmpty()) return;

    beginResetModel();  // 重建
    rooms_.clear();
    endResetModel();
}



QString RoomModel::ipAt(int row){
    // 返回房间ip
    if(row < 0 || row >= rooms_.size()) return QString();
    return rooms_[row].ip;
}

int RoomModel::portAt(int row){
    // 返回房间端口
    if(row < 0 || row >= rooms_.size()) return 0;
    return rooms_[row].port;
}

int RoomModel::indexFromId(QString& id){
    // 根据索引返回id
    for(int i = 0; i < rooms_.size(); i++){
        if(rooms_[i].id == id) return i;
    }
    return -1;
}