// 龙玟吉负责部分
#pragma once

#include <QObject>
#include <QVariantMap>
#include <QByteArray>
#include <QPoint>
#include <QDateTime>


class Step;
class ChessGame : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList pieces READ pieces NOTIFY piecesChanged)
    Q_PROPERTY(QString checkText READ checkText NOTIFY checkMessageChanged)
    Q_PROPERTY(QVariantList possibleMove READ possibleMove NOTIFY possibleMovesChanged)
    Q_PROPERTY(QVariantMap lastMove READ lastMove NOTIFY lastMoveChanged)
    Q_PROPERTY(QString modeText READ modeText NOTIFY modeChanged)
    Q_PROPERTY(bool side READ side NOTIFY sideInit)
    Q_PROPERTY(QString opponentPlayerName READ opponentPlayerName NOTIFY sideInit)
    Q_PROPERTY(bool turn READ turn NOTIFY turnChanged)
    Q_PROPERTY(int turnCount READ turnCount NOTIFY turnChanged)
    Q_PROPERTY(bool aiThinking READ aiThinking NOTIFY aiThinkingChanged)
    Q_PROPERTY(bool gameOver READ gameOver NOTIFY gameOverChanged)
    Q_PROPERTY(QString gameOverText READ gameOverText NOTIFY gameOverChanged)

public:
    explicit ChessGame(QObject *parent = nullptr);
    ~ChessGame();

    QVariantList pieces() const;
    QString checkText() const;
    QVariantList possibleMove() const;
    QVariantMap lastMove() const;
    QString modeText() const;
    bool side() const;
    bool turn() const;
    int turnCount() const;
    bool aiThinking() const;
    bool gameOver() const;
    QString gameOverText() const;
    QString opponentPlayerName() const;



    bool localTurn() const;
    void setPlayerName(QString name);
    void setOpponentPlayerName(QString name);
    QString returnPlayerName();
    QString returnOpponentPlayerName();

    Q_INVOKABLE void clickCell(int row, int col);// 点击处理

    void clearBoard();                          // 清空棋盘
    void startReplayGame(QString endGameid, QString endGamename, QString mode, bool side);                          // 开始复现
    void replayMove(int frow, int fcol, int trow, int tcol, int moveid, int killid, bool emitSignal = true);        // 复现前进一步
    void replaybackMove(int frow, int fcol, int trow, int tcol, int moveid, int killid, bool emitSignal = true);    // 复现后退一步

    void startAiGame();                         // 开始人机对战
    void startNetworkGame(bool sideIsRed);  // 开始网络对战
    void PlayerRemoteMove(int fromRow, int fromCol, int toRow, int toCol);
    void AiEngineMove(int fromRow, int fromCol, int toRow, int toCol);
    void undoLastStep();                        // 悔棋
    void opponentSurrender();
    void surrender();                           // 认输

    void loadEndGame(QJsonObject object);       // 加载残局
    void sendHistroy();                         // 发送数据保存战绩



signals:
    void piecesChanged();            // 棋子状态变化
    void checkMessageChanged();      // 将军文本变化
    void possibleMovesChanged();     // 可以移动的点位变化
    void lastMoveChanged();          // 最后一步轨迹
    void modeChanged();              // 模式文本
    void sideInit();                 // 初始化阵营
    void turnChanged();              // 执棋变化
    void aiThinkingChanged();        // ai思考
    void gameOverChanged();          // 游戏结束


    void pieceSound();               // 触发棋子音效
    void checkSound();               // 触发将军音效
    void openMusic();                // 打开音乐
    void closeMusic();               // 关闭音乐

    void saveBattle(QVector<Step*> step, QDateTime time, int mode, QString endId, QString endName, QString redName, QString blackName, bool side, int result);

    void sendMove(int fromRow, int fromCol, int row, int col);
    void aiMoveRequested(const QString& fen);

private:
    enum PieceType{
        KING,SHI,XIANG,MA,CHE,PAO,BING
    };
    enum Mode{
        NoMode,AiMode,NetMode
    };
    enum Result{
        Win, Lost, Disconnect //胜利，失败，中断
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


    int getPieceId(int row, int col);   // 获取棋子id
    void click(int pieceId, int row, int col);  // 点击处理
    void trySelectPiece(int id);    // 尝试选择
    bool canSelect(int id);         // 阵营是否相同
    void tryMovePiece(int killId, int row, int col);// 移动处理
    bool sameColor(int id1, int id2); // 两个棋子是否是同阵营
    bool isMoveLegal(int killId, int row, int col); // 移动是否合法
    bool canMove(int killId, int row, int col); // 移动规则
    bool canMoveKing(int row, int col, int killid);
    bool canMoveSHI(int row, int col);
    bool canMoveXIANG(int row, int col);
    bool canMoveMA(int row, int col);
    bool canMoveCHE(int row, int col);
    bool canMovePAO(int row, int col, int killid);
    bool canMoveBING(int row, int col);
    bool isBottonSide(int pieceId); // 是否为底部玩家
    int getPieceCountAtLine(int frow, int fcol, int trow, int tcol);    // 直线上棋子个数
    int relation(int frow, int fcol, int trow, int tcol);   // 起始坐标和移动坐标之间的关系公式
    bool isAttacked(int row, int col);       // 是否会被攻击
    bool isChecked(bool side);          // 将军判断
    void move(int row, int col, int killid);    // 移动相关处理
    void killPiece(int killid);                 // 处死棋子
    void movePiece(int row, int col);           // 移动执行
    void updateCheckState();            // 检查将军状态
    bool hasAnyLegalMove(bool side);    // 还有没有合法走法
    bool updataGameOverState();         // 检查游戏是否结束
    void findAllPossiblePos();
    QString generateFEN();

    // 保存移动
    void saveStep(int fromRow, int fromCol, int toRow, int toCol, int selectId, int killId);
    void undoStep();


    QVector<Piece> pieces_;         // 棋子
    QVector<Step*> steps_;          // 移动记录
    QVariantMap lastMove_;          // 移动轨迹
    QVector<QPoint> possibleMoves_; // 可能的点位
    QString endGameText_ = QString("新棋局");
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

    QString endGameId_;          // 残局ID
    QDateTime time_;             // 对局开始时间
    bool playorReplay_;          // 游戏或复现

    QString playerName_;        // 我方游戏名
    QString opponentPlayerName_; // 敌方游戏名
};


