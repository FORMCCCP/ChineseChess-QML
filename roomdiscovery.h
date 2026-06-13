#pragma once

#include <QObject>

class RoomDiscovery : public QObject
{
    Q_OBJECT
public:
    explicit RoomDiscovery(QObject* parent = nullptr);
};


