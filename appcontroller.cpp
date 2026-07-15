#include "appcontroller.h"
#include "nettcp.h"

#include <QFile>
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QString>



AppController::AppController(QObject* parent)
    : QObject(parent)
{
    game_ = new ChessGame();
    net_ = new NetTcp(nullptr, this);
    histroy_ = new HistoryManager(nullptr, game_);
    roomDiscovery_ = new RoomDiscovery();
    engine_ = new EngineManger();



    page_ = MenuPage;
    emit endGamesChanged();

    undoTimer_ = new QTimer(this);  // 悔棋计时器，悔棋方向对方发送悔棋请求，如果15秒内对方没有选择同意或拒绝，就默认同意
    connect(undoTimer_, &QTimer::timeout, this, [this](){
        if(undoTimeCount_ == 0){
            acceptDialog();
            undoTimer_->stop();
            emit undoTimerCountChanged();
        }
        undoTimeCount_--;
        emit undoTimerCountChanged();
    });

    connect(game_, &ChessGame::aiMoveRequested, this, [this](const QString& fen){
        // ChessGame和Engine连接，玩家走完棋后，判断当前模式。为人机模式就发送fen,AI进行思考
        engine_->requestBestMove(fen);
    });

    connect(engine_, &EngineManger::bestMove, this, [this](int fromRow, int fromCol, int toRow, int toCol){
        // Ai思考完后，把起始点位和移动点位发给ChessGame进行棋子移动
        game_->AiEngineMove(fromRow, fromCol, toRow, toCol);
    });

    connect(game_, &ChessGame::sendMove, this, [this](int fromRow, int fromCol, int toRow, int toCol){
        // 网络对战，一方走完棋后，把走棋的点位通过NetTcp打包发送给对方
        QByteArray packet;
        packet.reserve(4);
        packet.append(static_cast<char>(fromRow));
        packet.append(static_cast<char>(fromCol));
        packet.append(static_cast<char>(toRow));
        packet.append(static_cast<char>(toCol));
        net_->writeMessage(CHESS_MOVE, packet);
    });
}


AppController::~AppController(){
    if(PlayorReplay_) game_->sendHistroy();
    engine_->stop();
    game_->deleteLater();
    histroy_->deleteLater();
    engine_->deleteLater();
}

ChessGame* AppController::game(){
    return game_;
}

QObject* AppController::roomListModel() const{
    return roomDiscovery_->roomListModel();
}

RoomDiscovery* AppController::roomDiscovery(){
    return roomDiscovery_;
}

int AppController::pageIndex() const{
    return static_cast<int>(page_);
}
QString AppController::connectionText() const{
    return connectionText_;
}
bool AppController::dialogVisible() const{
    return dialogVisible_;
}
bool AppController::dialogNeedsButton() const{
    return dialogNeedsButton_;
}
bool AppController::acceptButton() const{
    return acceptButton_;
}
bool AppController::rejectButton() const{
    return rejectButton_;
}
QString AppController::tinyHintText() const{
    return tinyHintText_;
}
QString AppController::dialogText() const{
    return dialogText_;
}
int AppController::undoTimerCount() const{
    return undoTimeCount_;
}



QVariantList AppController::endGames(){
    // 残局获取
    QVariantList list;
    for(int i = 1; ; i++){
        QFile file(QString(":/endGame/endGame%1.json").arg(i));
        if(!file.open(QIODevice::ReadOnly)){
            break;
        }

        QByteArray data = file.readAll();
        QJsonDocument jsonDoc = QJsonDocument::fromJson(data);
        QJsonObject rootObj = jsonDoc.object();
        jsonArray_.append(rootObj);

        QString name = rootObj.value("name").toString();
        QString id = rootObj.value("id").toString();
        qDebug()<<id<<name;

        QVariantMap map;
        map["id"] = id;
        map["name"] = name;
        list.append(map);
        file.close();
    }
    return list;
}

bool AppController::playorReplay() const{
    return PlayorReplay_;
}

QVariantList AppController::historyBattles(){
    return histroy_->historyBattles();
}
int AppController::replayStepsCount()const{
    return histroy_->stepsCount();
}
int AppController::replayCurrentStep()const{
    return histroy_->currentStep();
}









void AppController::showMainMenu(){
    if(netting_){
        netting_ = false;
    }
    net_->resetNetwork();

    roomDiscovery_->stopBrowsing();
    roomDiscovery_->stopHosting();
    page_ = MenuPage;
    leaveGame();
    emit pageChanged();
}
void AppController::showNetMenu(){
    page_ = NetPage;
    roomDiscovery_->startBrowsing();
    emit pageChanged();
}

void AppController::showHisMenu(){
    emit historyChanged();
    page_ = HistoryPage;
    emit pageChanged();
}

void AppController::startAiGame(){
    // 开始人机对战
    setReplay(true);
    page_ = GamePage;
    emit pageChanged();
    roomDiscovery_->stopBrowsing();
    game_->startAiGame();
}

void AppController::hostNetworkGame(const QString roomName, QString hosterName){
    // 服务端建房
    setReplay(true);
    net_->hostNet(roomName, hosterName);
    page_ = GamePage;
    emit pageChanged();
    game_->clearBoard();
    game_->setPlayerName(hosterName);
    netting_ = true;
}

void AppController::joinNetworkGame(QString ip, int port, QString serName){
    // 客户端进入
    const QString HostIp = ip.trimmed();
    if(HostIp.isEmpty() || port == 0 || port > 65535){
        showDialog(QString("请输入有效的Ip和端口"), true, false, InfoDialog);
        return;
    }
    leaveGame();
    game_->setPlayerName(serName);
    net_->joinNet(HostIp, port, serName);

    netting_ = true;
}

void AppController::enterNet(){
    // 进入联机房间
    setReplay(true);
    page_ = GamePage;
    emit pageChanged();
    roomDiscovery_->stopBrowsing();
    setConnectionText(QString());
}

void AppController::joinDiscoveredRoom(int index, QString serName){
    // 局域网直连
    joinNetworkGame(roomDiscovery_->roomIpAt(index), roomDiscovery_->roomPortAt(index), serName);
}

void AppController::requestUndo(){
    // 悔棋
    if(!game_->localTurn()){
        showDialog(QString("非己方回合无法悔棋"), true, false, InfoDialog);
        return;
    }
    if(!netting_){
        game_->undoLastStep();
        return;
    }

    showDialog(QString("是否要求悔棋"), true, true, ConfirmUndoDialog);

}

void AppController::surconfirmeRender(){
    // 确定是否认输
    if(!game_->localTurn()){
        showDialog(QString("非己方回合不能认输"), true, false, InfoDialog);
        return;
    }
    showDialog(QString("确定是否认输?"), true, true, SurrenderDialog);
}

void AppController::acceptDialog(){
    // 弹窗同意请求
    if(dialogType_ == ConfirmUndoDialog){
        // 悔棋判断
        net_->writeMessage(CHESS_UNDO_REQUEST, QByteArray());
        showDialog(QString("等待对方15秒内回复"), false, false, InfoDialog);
        return;
    }
    if(dialogType_ == UndoRequestDialog){
        // 悔棋请求
        QByteArray packet;
        packet.reserve(1);
        packet.append(static_cast<char>(1));
        net_->writeMessage(CHESS_UNDO_RESPONSE, packet);
        undoTimer_->stop();
        undoTimeCount_ = -1;
        emit undoTimerCountChanged();
        game_->undoLastStep();
    }

    if(dialogType_ == DisConnectDialog){
        // 断开连接
        showMainMenu();
    }
    if(dialogType_ == SurrenderDialog){
        // 对方投降
        surrender();
    }
    clearDialog();
}
void AppController::rejectDialog(){
    // 弹窗拒绝请求
    if(dialogType_ == UndoRequestDialog){
        QByteArray packet;
        packet.reserve(1);
        packet.append(static_cast<char>(0));
        net_->writeMessage(CHESS_UNDO_RESPONSE,packet);
        undoTimer_->stop();
        undoTimeCount_ = -1;
        emit undoTimerCountChanged();
    }
    clearDialog();
}


void AppController::closeDialog(){
    clearDialog();
}

void AppController::loadEndGame(QString id){
    // 读取残局文件
    if(id.isEmpty()){
        return;
    }
    QJsonObject rootObj;
    for(const QJsonValue obj : jsonArray_){
        if(obj.isObject()){
            rootObj = obj.toObject();
        }else continue;
        if(rootObj["id"] == id){
           game_->loadEndGame(rootObj);
            return;
        }
    }

}

void AppController::replayBattle(int index, QString id){
    setReplay(false);
    histroy_->replayBattle(index);
    loadEndGame(id);
    page_ = GamePage;

    emit pageChanged();
    emit replayCurrentStepChanged();
    emit replayStepsCountChanged();
}

void AppController::deleteBattle(QString timeData){
    if(!histroy_->deleteBattle(timeData)){
        qDebug()<<"删除战局失败";
        return;
    }
    emit historyChanged();
}

void AppController::moveNext(){
    histroy_->moveNext();
    emit replayCurrentStepChanged();
}
void AppController::moveBack(){
    histroy_->moveBack();
    emit replayCurrentStepChanged();
}

void AppController::moveTo(int targetStep){
    histroy_->moveTo(targetStep);
    emit replayCurrentStepChanged();
}



void AppController::setReplay(bool replay){
    PlayorReplay_ = replay;
    emit playorReplayChanged();
}


void AppController::leaveGame(){
    // 离开游戏
    clearDialog();
    game_->clearBoard();
    emit game_->closeMusic();
}

void AppController::showDialog(QString text, bool needAccept, bool needReject, DialogTypes type){
    if(type == NoDialog) return;
    dialogVisible_ = true;
    dialogNeedsButton_ = needAccept || needReject;
    acceptButton_ = needAccept;
    rejectButton_ = needReject;
    dialogText_ = text;
    dialogType_ = type;

    emit dialogChanged();
}


void AppController::setConnectionText(QString text){
    // 设置连接文本
    if(connectionText_ == text) return;
    connectionText_ = text;
    emit connectionTextChanged();
}

void AppController::clearDialog(){
    // 清除消息框
    if(!dialogVisible_ && dialogText_.isEmpty() && dialogType_ == NoDialog) return;
    dialogVisible_ = false;
    dialogNeedsButton_ = false;
    rejectButton_ = false;
    acceptButton_ = false;
    dialogText_.clear();
    dialogType_ = NoDialog;
    dialogText_ = QString();
    tinyHintText_ = QString();
    emit dialogChanged();
}

void AppController::surrender(){
    // 投降认输
    if(netting_){
        net_->writeMessage(CHESS_SURRENDER, QByteArray());
    }
    game_->surrender();
}

void AppController::carryMessage(QByteArray& data){
    if(data.isEmpty()) return;
    MessageType cmd = static_cast<MessageType>(data[0]);
    QVector<int> payload;
    for(int i = 1; i<data.size(); i++){
        payload.append(static_cast<int>(data[i]));
    }

    switch(cmd){
    case CHESS_INIT: {
        if(payload.size() >= 2){
            game_->startNetworkGame(payload[0] != 1);
            int nameLen = payload[1];
            QString hosterName = QString::fromUtf8(data.mid(3, nameLen));

            game_->setOpponentPlayerName(hosterName);
        }
        return;
    }
    case CHESS_REINIT: {
        if(payload.size() >= 1){
            int nameLen = payload[0];
            QString serName = QString::fromUtf8(data.mid(2, nameLen));
            game_->setOpponentPlayerName(serName);
        }
        return;
    }
    case CHESS_MOVE: {
        if(payload.size() >= 4){
            int frow = 9 - payload[0];
            int fcol = 8 - payload[1];
            int trow = 9 - payload[2];
            int tcol = 8 - payload[3];
            game_->PlayerRemoteMove(frow, fcol, trow, tcol);
        }
        return;
    }
    case CHESS_SURRENDER: {
        game_->opponentSurrender();
        return;
    }
    case CHESS_UNDO_REQUEST: {
        showDialog(QString("对方请求悔棋"), true, true, UndoRequestDialog);
        undoTimer_->start(1000);
        undoTimeCount_ = 15;
        emit undoTimerCountChanged();
        return;
    }
    case CHESS_UNDO_RESPONSE: {
        if(payload.size() >= 1){
            if(payload[0] == 1){
                clearDialog();
                game_->undoLastStep();
                showDialog(QString("对方同意悔棋"), true, false, InfoDialog);
            }else{
                showDialog(QString("对方拒绝悔棋"), true, false, InfoDialog);
            }
        }
        return;
    }
    }
    return;
}