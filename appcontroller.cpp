#include "appcontroller.h"

#include <QFile>
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QString>



AppController::AppController(QObject* parent)
    : QObject(parent)
{
    game_ = new ChessGame();
    histroy_ = new HistoryManager(nullptr, game_);



    page_ = MenuPage;
    emit endGamesChanged();
}


AppController::~AppController(){
    if(PlayorReplay_) game_->sendHistroy();
    game_->deleteLater();
    histroy_->deleteLater();
}

ChessGame* AppController::game(){
    return game_;
}

int AppController::pageIndex() const{
    return static_cast<int>(page_);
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
    page_ = MenuPage;
    leaveGame();
    emit pageChanged();
}
void AppController::showNetMenu(){
    page_ = NetPage;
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

    game_->startAiGame();
}



void AppController::requestUndo(){
    // 悔棋
    if(!game_->localTurn()){
        return;
    }
    game_->undoLastStep();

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

    if(dialogType_ == SurrenderDialog){
        surrender();
    }

    clearDialog();
}
void AppController::rejectDialog(){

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
    game_->surrender();
}