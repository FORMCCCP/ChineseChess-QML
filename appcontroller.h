#pragma once

#include <QObject>
#include <QTimer>
#include <QQmlEngine>
#include <QJsonArray>

#include "chessgame.h"
#include "enumTypes.h"
#include "enginemanger.h"
#include "roomdiscovery.h"
#include "historymanager.h"


class NetTcp;
class AppController : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int pageIndex READ pageIndex NOTIFY pageChanged)                             // 当前页面
    Q_PROPERTY(QString connectionText READ connectionText NOTIFY connectionTextChanged)
    Q_PROPERTY(bool dialogVisible READ dialogVisible NOTIFY dialogChanged)
    Q_PROPERTY(bool dialogNeedsButton READ dialogNeedsButton NOTIFY dialogChanged)
    Q_PROPERTY(bool acceptButton READ acceptButton NOTIFY dialogChanged)
    Q_PROPERTY(bool rejectButton READ rejectButton NOTIFY dialogChanged)
    Q_PROPERTY(QString tinyHintText READ tinyHintText NOTIFY dialogChanged)
    Q_PROPERTY(QString dialogText READ dialogText NOTIFY dialogChanged)
    Q_PROPERTY(QVariantList endGames READ endGames NOTIFY endGamesChanged)
    Q_PROPERTY(bool playorReplay READ playorReplay NOTIFY playorReplayChanged)

    Q_PROPERTY(QVariantList historyBattles READ historyBattles NOTIFY historyChanged)
    Q_PROPERTY(int replayStepsCount READ replayStepsCount NOTIFY replayStepsCountChanged)
    Q_PROPERTY(int replayCurrentStep READ replayCurrentStep NOTIFY replayCurrentStepChanged)

    Q_PROPERTY(int undoTimerCount READ undoTimerCount NOTIFY undoTimerCountChanged)

    Q_PROPERTY(QObject* roomListModel READ roomListModel CONSTANT)

public:
    explicit AppController(QObject* parent = nullptr);
    ~AppController();

    Q_INVOKABLE ChessGame* game();      // ChessGame对象
    RoomDiscovery* roomDiscovery();
    QObject* roomListModel() const;

    int pageIndex() const;          // 页码
    QString connectionText() const;
    bool dialogVisible() const;     // 消息框显示
    bool dialogNeedsButton() const; // 消息框按钮需求
    bool acceptButton() const;      // 确定按钮
    bool rejectButton() const;      // 拒绝按钮
    QString tinyHintText() const;   // 小字提示
    QString dialogText() const;     // 大字提示
    QVariantList endGames();        // 残局列表
    bool playorReplay() const;      // 游玩或复现标识
    QVariantList historyBattles();  // 历史战绩列表
    int replayStepsCount() const;   // 当前复现战局总步数
    int replayCurrentStep() const;  // 当前复现战局的当前步数
    int undoTimerCount() const;


    Q_INVOKABLE void showMainMenu();    // 主页面
    Q_INVOKABLE void showNetMenu();     // 网络界面
    Q_INVOKABLE void showHisMenu();     // 历史界面
    Q_INVOKABLE void startAiGame();     // 开始人机对战
    Q_INVOKABLE void hostNetworkGame(const QString roomName, QString hosterName);   // 建房(服务端)
    Q_INVOKABLE void joinNetworkGame(QString ip, int port, QString serName);    // 进入房间(客户端)
    Q_INVOKABLE void joinDiscoveredRoom(int index, QString serName);             // 通过局域网进入房间

    Q_INVOKABLE void requestUndo();     // 悔棋请求
    Q_INVOKABLE void surconfirmeRender();// 确认投降

    Q_INVOKABLE void acceptDialog();    // 接受消息框
    Q_INVOKABLE void rejectDialog();    // 拒绝消息框
    Q_INVOKABLE void closeDialog();     // 关闭消息框

    Q_INVOKABLE void loadEndGame(QString path); // 进入残局


    Q_INVOKABLE void replayBattle(int index, QString id);   // 加载复现棋局
    Q_INVOKABLE void deleteBattle(QString timeData);
    Q_INVOKABLE void moveNext();    // 下一步
    Q_INVOKABLE void moveBack();    // 上一步
    Q_INVOKABLE void moveTo(int targetStep); // 跳转到指定步


    void enterNet();
    void carryMessage(QByteArray& data);
    void setReplay(bool replay);    // 设置当前棋盘是复现还是游玩
    void leaveGame();       // 离开游戏
    void showDialog(QString text, bool needAccept, bool needReject, DialogTypes type);  // 消息框显示
    void clearDialog(); // 清空重置消息框
    void surrender();   // 投降
    void setConnectionText(QString text);



signals:
    void pageChanged();                 // 页码切换
    void dialogChanged();               // 消息框信号
    void connectionTextChanged();
    void undoTimerCountChanged();

    void endGamesChanged();             // 残局信息初始化(只使用一次)
    void playorReplayChanged();         // 该棋局是游玩还是复现
    void historyChanged();              // 历史战绩变化
    void replayStepsCountChanged();     // 复现总步数
    void replayCurrentStepChanged();    // 复现现在步数

private:
    enum Page{
        MenuPage,NetPage,GamePage,HistoryPage
    };


    ChessGame* game_ = nullptr; // 游戏
    HistoryManager* histroy_ = nullptr;
    EngineManger* engine_ = nullptr; // 引擎
    RoomDiscovery* roomDiscovery_ = nullptr; // 房间
    NetTcp* net_ = nullptr; // TCP网络

    bool netting_ = false;

    Page page_;
    QString connectionText_;

    bool dialogVisible_ = false;    // 消息框显示
    bool dialogNeedsButton_;        // 消息框是否需要按钮
    bool acceptButton_;             // 同意按钮
    bool rejectButton_;             // 拒绝按钮
    QString tinyHintText_;          // 小字提示
    QString dialogText_;            // 文本
    DialogTypes dialogType_ = NoDialog;        // 消息框类型

    bool PlayorReplay_ = true;         // 游玩还是复现
    QJsonArray jsonArray_;      // 残局保存

    QTimer* undoTimer_;         // 悔棋计时器
    int undoTimeCount_ = -1;     // 悔棋计时
};


