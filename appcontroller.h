#pragma once

#include <QObject>
#include <QTimer>
#include <QQmlEngine>

#include "chessgame.h"
#include "enumTypes.h"
#include "enginemanger.h"
#include "roomdiscovery.h"


class NetTcp;
class AppController : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int pageIndex READ pageIndex NOTIFY pageChanged)                             // 当前页面

public:
    explicit AppController(QObject* parent = nullptr);
    ~AppController();

    Q_INVOKABLE ChessGame* game();

    int pageIndex() const;

    Q_INVOKABLE void showMainMenu();
    Q_INVOKABLE void showNetMenu();

signals:
    void pageChanged();

private:
    enum Page{
        MenuPage,NetPage,GamePage,
    };

    ChessGame* game_ = nullptr; // 游戏
    EngineManger* engine_ = nullptr; // 引擎
    RoomDiscovery* roomDiscovery_ = nullptr; // 房间
    NetTcp* net_ = nullptr; // TCP网络

    Page page_;

};


