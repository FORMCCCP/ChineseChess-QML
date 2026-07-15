#include "roommodel.h"

RoomModel::RoomModel(QObject *parent) : QAbstractListModel(parent) { }

int RoomModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) return 0;
    return m_rooms.size();
}

QVariant RoomModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_rooms.size())
        return QVariant();

    const RoomInfo &room = m_rooms.at(index.row());
    switch (role) {
        case NameRole: return room.name;
        case HostRole: return room.hostAddress;
        case CurrentRole: return room.currentPlayers;
        case MaxRole: return room.maxPlayers;
        default: return QVariant();
    }
}

QHash<int, QByteArray> RoomModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[NameRole] = "roomName";
    roles[HostRole] = "hostAddress";
    roles[CurrentRole] = "currentPlayers";
    roles[MaxRole] = "maxPlayers";
    return roles;
}

void RoomModel::addOrUpdateRoom(const QString &name, const QString &host, int current, int max)
{
    // 查找是否已存在（按名字或地址去重）
    for (int i = 0; i < m_rooms.size(); ++i) {
        if (m_rooms[i].name == name && m_rooms[i].hostAddress == host) {
            // 更新信息
            m_rooms[i].currentPlayers = current;
            m_rooms[i].maxPlayers = max;
            emit dataChanged(index(i), index(i));
            return;
        }
    }
    // 新增
    beginInsertRows(QModelIndex(), m_rooms.size(), m_rooms.size());
    m_rooms.append({name, host, current, max});
    endInsertRows();
}

void RoomModel::clear()
{
    if (m_rooms.isEmpty()) return;
    beginResetModel();
    m_rooms.clear();
    endResetModel();
}
