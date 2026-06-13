#include "roommodel.h"

RoomModel::RoomModel(QObject* parent)
    : QAbstractListModel(parent)
{}


int RoomModel::rowCount(const QModelIndex& parent) const{

}
QVariant RoomModel::data(const QModelIndex& index, int role) const{

}
QHash<int, QByteArray> RoomModel::roleNames() const{

}