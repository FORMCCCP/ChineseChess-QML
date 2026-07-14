#pragma once

#include <QObject>
#include <QVariantMap>
#include <QPoint>

#include "enumTypes.h"

class Step;
class ChessGame : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList pieces READ pieces NOTIFY piecesChanged)


public:
    explicit ChessGame(QObject *parent = nullptr);

    QVariantList pieces() const;
    // QVariantList possibleMove() const;


    // Q_INVOKABLE void clickCell(int row, int col);// 点击处理

signals:
    void piecesChanged();            // 棋子状态变化


private:
    enum PieceType{
        KING,SHI,XIANG,MA,CHE,PAO,BING
    };
    enum Mode{
        NoMode,AiMode,NetMode
    };
    struct Piece{
        int row;
        int col;
        int id;
        bool dead;
        bool red;
        PieceType type;
    };
    void resetState();  // 重置游戏状态
    void loadPieces(bool rotateForRed); // 加载棋子
    void rotatePiece(Piece& piece);     // 翻转棋子坐标
    QString imageSource(const Piece& piece) const;    // 图片资源





    QVector<Piece> pieces_;         // 棋子
    int selectedId_ = -1;       // 选中棋子ID
    bool turn_ = true;          // 当前回合
    bool side_;                 // 玩家阵营
    int turnCount_ = 1;         // 当前回合数
    Mode mode_ = NoMode;        // 当前游戏模式
    bool redCheck_ = false;     // 红方将军情况
    bool blackCheck_ = false;   // 黑方将军情况
    QString checkMessage_;      // 将军消息
    bool gameOver_ = false;     // 游戏结束标志
    QString gameOverText_;
    bool gameBegin_ = false;    // 游戏开始
    bool aiThinking_ = false;   // AI思考标志

};


