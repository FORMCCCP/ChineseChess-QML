
#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QVector>
#include <QDateTime>
#include <QJsonArray>

class Step;
class ChessGame;
class HistoryManager : public QObject
{
    Q_OBJECT

public:
    explicit HistoryManager(QObject* parent = nullptr, ChessGame* games = nullptr);

    QVariantList historyBattles();

    int stepsCount() const { return stepsCount_; }
    int currentStep() const { return currentStep_; }


    void moveNext();                                                // 下一步
    void moveBack();                                                // 上一步
    void moveTo(int targetStep);                                    // 跳转到指定步(进度条使用)
    void updateHistorys();                                          // 读取文件，更新历史战绩
    void replayBattle(int index);                                   // 重现对局
    void saveBattle(int oppoent, bool side, int result);            // 保存对局
    bool deleteBattle(QString timeData);                            // 删除棋局



private:
    ChessGame* game_;

    QVector<Step*> steps_;
    QString endgameId_;
    QString endgameName_;
    QDateTime time_;
    QString redName_;
    QString blackName_;

    int stepsCount_ = 0;    // 当前历史对局的总步数
    int currentStep_ = 0;   // 当前历史对局复现时已经走了几步
    QJsonArray jsonHistoryArray_;   // 历史战绩对象保存
};


