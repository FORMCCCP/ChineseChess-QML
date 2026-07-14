#pragma once

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

#include "enumTypes.h"
#include "appcontroller.h"

class NetTcp : public QObject
{
    Q_OBJECT
public:
    explicit NetTcp(QObject* parent = nullptr, AppController* controller = nullptr);

private:
    AppController* controller_;
};


