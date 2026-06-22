#pragma once

#include <QObject>
#include <QTimer>
#include <QQmlEngine>
#include <QJsonArray>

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
    Q_PROPERTY(bool dialogVisible READ dialogVisible NOTIFY dialogChanged)
    Q_PROPERTY(bool dialogNeedsButton READ dialogNeedsButton NOTIFY dialogChanged)
    Q_PROPERTY(bool acceptButton READ acceptButton NOTIFY dialogChanged)
    Q_PROPERTY(bool rejectButton READ rejectButton NOTIFY dialogChanged)
    Q_PROPERTY(QString tinyHintText READ tinyHintText NOTIFY dialogChanged)
    Q_PROPERTY(QString dialogText READ dialogText NOTIFY dialogChanged)
    Q_PROPERTY(QVariantList endGames READ endGames NOTIFY endGamesChanged)

public:
    explicit AppController(QObject* parent = nullptr);
    ~AppController();

    Q_INVOKABLE ChessGame* game();

    int pageIndex() const;
    bool dialogVisible() const;
    bool dialogNeedsButton() const;
    bool acceptButton() const;
    bool rejectButton() const;
    QString tinyHintText() const;
    QString dialogText() const;
    QVariantList endGames();



    Q_INVOKABLE void showMainMenu();    // 主页面
    Q_INVOKABLE void showNetMenu();     // 网络界面
    Q_INVOKABLE void startAiGame();     // 开始人机对战

    Q_INVOKABLE void requestUndo();     // 悔棋请求
    Q_INVOKABLE void surconfirmeRender();// 确认投降

    Q_INVOKABLE void acceptDialog();    // 接受消息框
    Q_INVOKABLE void rejectDialog();    // 拒绝消息框
    Q_INVOKABLE void closeDialog();     // 关闭消息框

    Q_INVOKABLE void loadEndGame(QString path); // 进入残局

    void leaveGame();       // 离开游戏
    void showDialog(QString text, bool needAccept, bool needReject, DialogTypes type);  // 消息框显示
    void clearDialog(); // 清空重置消息框
    void surrender();   // 投降



signals:
    void pageChanged();
    void dialogChanged();   // 消息框信号

    void endGamesChanged();

private:
    enum Page{
        MenuPage,NetPage,GamePage,
    };

    ChessGame* game_ = nullptr; // 游戏
    EngineManger* engine_ = nullptr; // 引擎
    RoomDiscovery* roomDiscovery_ = nullptr; // 房间
    NetTcp* net_ = nullptr; // TCP网络

    Page page_;

    bool dialogVisible_ = false;    // 消息框显示
    bool dialogNeedsButton_;        // 消息框是否需要按钮
    bool acceptButton_;             // 同意按钮
    bool rejectButton_;             // 拒绝按钮
    QString tinyHintText_;          // 小字提示
    QString dialogText_;            // 文本
    DialogTypes dialogType_ = NoDialog;        // 消息框类型


    QJsonArray jsonArray_;      // 残局保存
};


