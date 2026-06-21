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



    Q_INVOKABLE void showMainMenu();    // 主页面
    Q_INVOKABLE void showNetMenu();     // 网络界面
    Q_INVOKABLE void startAiGame();     // 开始人机对战

    Q_INVOKABLE void requestUndo();     // 悔棋请求
    Q_INVOKABLE void surconfirmeRender();// 投降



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


