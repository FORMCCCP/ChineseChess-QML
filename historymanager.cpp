#include "historymanager.h"
#include "chessgame.h"
#include "Step.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QByteArray>
#include <QList>
#include <QTextStream>
#include <QCoreApplication>
#include <QDir>

HistoryManager::HistoryManager(QObject* parent, ChessGame* games)
    : QObject(parent)
    , game_(games)
{
    updateHistorys();   // 启动游戏时更新一次战绩列表

    connect(game_, &ChessGame::saveBattle, this, [this](QVector<Step*> step, QDateTime time, int mode, QString endId, QString endName, QString redName, QString blackName, bool side, int result){
        // 保存连接
        steps_ = step;
        endgameId_ = endId;
        endgameName_ = endName;
        time_ = time;
        redName_ = redName;
        blackName_ = blackName;
        saveBattle(mode, side, result);
        steps_.clear();
    });

}

QVariantList HistoryManager::historyBattles(){
    // 返回历史战绩
    // 每次进入历史战绩页面时就会更新一次

    QVariantList list;
    for(int i = 0; i < jsonHistoryArray_.size(); i++){
        QJsonObject jsonObj = jsonHistoryArray_[i].toObject();

        QVariantMap map;
        map["data"] = jsonObj.value("data").toString();
        map["mode"] = jsonObj.value("mode").toString();
        map["result"] = jsonObj.value("result").toString();
        map["side"] = jsonObj.value("side").toBool();
        map["endGameid"] = jsonObj.value("endGameid").toString();
        map["endGamename"] = jsonObj.value("endGamename").toString();
        map["black"] = jsonObj.value("black").toString();
        map["red"] = jsonObj.value("red").toString();

        list.append(map);
    }
    return list;
}


void HistoryManager::updateHistorys(){
    // 确保 history 目录存在
    QDir().mkpath(QCoreApplication::applicationDirPath() + "/history");

    QString filePath = QCoreApplication::applicationDirPath() + "/history/BattleHistory.json";
    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly)){
        qDebug()<<"读取历史战绩失败";
        return;
    }
    QByteArray data = file.readAll();
    file.close();

    if(data.isEmpty()){
        return;
    }

    jsonHistoryArray_ = QJsonArray();

    int start = 0;  // 分割起始点
    int braceCount = 0;

    for(int i = 0; i < data.size(); ++i){
        if(data[i] == '{'){
            if(braceCount == 0){
                start = i;
            }
            braceCount++;
        }else if(data[i] == '}'){
            braceCount--;
            if(braceCount == 0){

                QByteArray jsonStr = data.mid(start, i - start + 1);
                QJsonDocument doc = QJsonDocument::fromJson(jsonStr);
                if(doc.isObject()){
                    QJsonObject jsonObj = doc.object();
                    jsonHistoryArray_.prepend(jsonObj); // 保存每条记录的对象，用于加载时直接使用
                }
            }
        }
    }
}







void HistoryManager::saveBattle(int mode, bool side, int result){
    // 保存对战
    // 确保 history 目录存在
    QDir().mkpath(QCoreApplication::applicationDirPath() + "/history");

    /*  历史战绩保存格式
     *
     *  日期data:
     *  模式mode:
     *  残局IDendGameid:
     *  残局名endGamename:
     *  红方red:
     *  黑方black:
     *  我方阵营side:
     *  结果result:
     *  步骤step:[{
     *      起始行frow:
     *      起始列fcol:
     *      移动行trow:
     *      移动列tcol:
     *      移动棋子moveid:
     *      被吃棋子killid:
     *      },]
     */
    QString filePath = QCoreApplication::applicationDirPath() + "/history/BattleHistory.json";
    QFile file(filePath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Append)){
        qDebug()<<"打开历史文件失败"<<file.error();
        return;
    }

    QJsonObject rootObj;    // 根对象
    rootObj["data"] = time_.toString();

    if(mode == 0){
        rootObj["mode"] = "Ai对战";
    }else{
        rootObj["mode"] = "网络对战";
    }

    if(!endgameId_.isEmpty()){
        rootObj["endGameid"] = endgameId_;
    }else{
        rootObj["endGameid"] = QString();
    }

    if(!endgameName_.isEmpty()){
        rootObj["endGamename"] = endgameName_;
    }else{
        rootObj["endGamename"] = QString();
    }


    rootObj["red"] = redName_;
    rootObj["black"] = blackName_;
    rootObj["side"] = side;
    if(result == 0){
        rootObj["result"] = "胜利";
    }else if(result == 1){
        rootObj["result"] = "失败";
    }else if(result == 2){
        rootObj["result"] = "中断";
    }


    QJsonArray stepArray;
    for(const Step* step: steps_){
        QJsonObject stepObj;    // 每一步就是一个对象
        stepObj["frow"] = step->getFrow();
        stepObj["fcol"] = step->getFcol();
        stepObj["trow"] = step->getTrow();
        stepObj["tcol"] = step->getTcol();
        stepObj["moveid"] = step->getMoveid();
        stepObj["killid"] = step->getKillid();
        stepArray.append(stepObj);
    }

    rootObj["step"] = stepArray;

    QJsonDocument doc(rootObj);

    if(file.write(doc.toJson(QJsonDocument::Compact))){
        qDebug()<<"保存成功";
        file.write("\n");
        endgameId_.clear();
        endgameName_.clear();
        time_ = QDateTime();
        redName_.clear();
        blackName_.clear();
        file.close();
        updateHistorys();
    }else{
        qDebug()<<"保存失败";
        file.close();
    }

}





void HistoryManager::replayBattle(int index){
    // 重现战局
    if(!steps_.isEmpty()){
        qDeleteAll(steps_);
        steps_.clear();
    }

    QJsonObject jsonObj;
    jsonObj = jsonHistoryArray_[index].toObject();

    QString endGameid = jsonObj.value("endGameid").toString();
    QString endGamename = jsonObj.value("endGamename").toString();
    QString mode = jsonObj.value("mode").toString();
    bool side = jsonObj.value("side").toBool();

    QJsonArray steps = jsonObj.value("step").toArray();

    stepsCount_ = 0;
    currentStep_ = 0;
    for(const QJsonValue& step : steps){
        if(!step.isObject()){
            continue;
        }
        int frow = step["frow"].toInt();
        int fcol = step["fcol"].toInt();
        int trow = step["trow"].toInt();
        int tcol = step["tcol"].toInt();
        int mid = step["moveid"].toInt();
        int kid = step["killid"].toInt();
        Step* s = new Step(frow, fcol, trow, tcol, mid, kid);
        steps_.append(s);
    }
    stepsCount_ = steps_.size();

    game_->startReplayGame(endGameid, endGamename, mode, side);
}


void HistoryManager::moveNext(){
    // 向前一步
    if(currentStep_ >= stepsCount_) return;
    Step* step = steps_.at(currentStep_);
    int frow = step->getFrow();
    int fcol = step->getFcol();
    int trow = step->getTrow();
    int tcol = step->getTcol();
    int moveid = step->getMoveid();
    int killid = step->getKillid();


    game_->replayMove(frow, fcol, trow, tcol, moveid, killid);
    currentStep_++;
    qDebug()<<"下一步"<<moveid<<killid;
}


void HistoryManager::moveBack(){
    // 向后一步
    if(currentStep_ <= 0) return;
    Step* step = steps_.at(currentStep_ - 1);
    int frow = step->getFrow();
    int fcol = step->getFcol();
    int trow = step->getTrow();
    int tcol = step->getTcol();
    int moveid = step->getMoveid();
    int killid = step->getKillid();

    game_->replaybackMove(frow, fcol, trow, tcol, moveid, killid);
    currentStep_--;
    qDebug()<<"上一步"<<moveid<<killid;
}



void HistoryManager::moveTo(int targetStep){
    // 跳转到指定步数
    if(targetStep < 0 || targetStep > stepsCount_) return;
    if(targetStep == currentStep_) return;

    if(targetStep > currentStep_){
        for(int i = currentStep_; i < targetStep; ++i){
            Step* step = steps_.at(i);
            bool isLast = (i == targetStep - 1);
            game_->replayMove(step->getFrow(), step->getFcol(), step->getTrow(), step->getTcol(), step->getMoveid(), step->getKillid(), isLast);
        }
    } else {
        for(int i = currentStep_ - 1; i >= targetStep; --i){
            Step* step = steps_.at(i);
            bool isLast = (i == targetStep);
            game_->replaybackMove(step->getFrow(), step->getFcol(), step->getTrow(), step->getTcol(), step->getMoveid(), step->getKillid(), isLast);
        }
    }

    currentStep_ = targetStep; // 现在步数改为目的步数
}





bool HistoryManager::deleteBattle(QString timeData){
    // 删除历史战绩条目
    QDir().mkpath(QCoreApplication::applicationDirPath() + "/history");
    QString filePath = QCoreApplication::applicationDirPath() + "/history/BattleHistory.json";
    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly)){
        qDebug()<<"打开历史文件失败"<<file.error();
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QByteArray newData;
    int start = 0;
    int braceCount = 0;

    for(int i = 0; i < data.size(); ++i){
        if(data[i] == '{'){
            if(braceCount == 0){
                start = i;
            }
            braceCount++;
        }else if(data[i] == '}'){
            braceCount--;
            if(braceCount == 0){
                QByteArray jsonStr = data.mid(start, i - start + 1);
                QJsonDocument doc = QJsonDocument::fromJson(jsonStr);

                if(doc.isObject() && doc.object()["data"].toString() == timeData){
                    continue;
                }

                newData.append(jsonStr);
            }
        }
    }

    if(!file.open(QIODevice::WriteOnly)){
        qDebug()<<"文件打开失败";
        return false;
    }
    file.write(newData);
    file.close();

    for (int i = 0; i < jsonHistoryArray_.size(); ++i) {
        if (jsonHistoryArray_[i].toObject().value("data").toString() == timeData) {
            jsonHistoryArray_.removeAt(i);
            break;
        }
    }
    // updateHistorys();
    return true;
}
