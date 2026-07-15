#include "chessgame.h"
#include "Step.h"
#include <QDir>
#include <QCoreApplication>
#include <QDebug>
#include <QJsonParseError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QString>

ChessGame::ChessGame(QObject* parent)
    : QObject(parent)
{
    // 确保在应用程序目录下创建 history 和 engine 目录（而非当前工作目录）
    const QString appDir = QCoreApplication::applicationDirPath();
    QDir dir(appDir);
    dir.mkdir("history");
    dir.mkdir("engine");
}

ChessGame::~ChessGame(){
}

QVariantList ChessGame::pieces() const{
    QVariantList list;
    list.reserve(pieces_.size());   // 预先分配空间
    for(const Piece& piece : pieces_){
        QVariantMap map; // 以键值对的形式存储棋子信息
        map["id"] = piece.id;
        map["row"] = piece.row;
        map["col"] = piece.col;
        map["dead"] = piece.dead;
        map["red"] = piece.red;
        map["imageSource"] = imageSource(piece);
        map["selected"] = selectedId_;
        list.append(map);
    }

    return list;
}

QString ChessGame::checkText() const{
    return checkMessage_;
}

QVariantList ChessGame::possibleMove() const{
    // 以选择棋子可移动点位
    QVariantList list;
    list.reserve(possibleMoves_.size());
    for(const QPoint& point : possibleMoves_){
        QVariantMap map;
        map["row"] = point.x();
        map["col"] = point.y();
        list.append(map);
    }
    return list;
}

QVariantMap ChessGame::lastMove() const{
    // 移动轨迹
    return lastMove_;
}

QString ChessGame::modeText() const{
    // 模式文本
    if(mode_ == AiMode) return QString("人机对战-" + endGameText_);
    if(mode_ == NetMode) return QString("网络对战");
    return QString("游戏未开始");
}

bool ChessGame::side() const{
    return side_;
}

bool ChessGame::turn() const{
    return turn_;
}

int ChessGame::turnCount() const{
    return turnCount_;
}

bool ChessGame::aiThinking() const{
    return aiThinking_;
}

bool ChessGame::gameOver() const{
    return gameOver_;
}
QString ChessGame::gameOverText() const{
    return gameOverText_;
}

QString ChessGame::opponentPlayerName() const{
    return opponentPlayerName_;
}


bool ChessGame::localTurn() const{
    // 是否是本地的回合
    return side_ == turn_;
}
void ChessGame::setPlayerName(QString name){
    // 设置我方名字
    playerName_ = name;
}
void ChessGame::setOpponentPlayerName(QString name){
    // 设置敌方名字
    opponentPlayerName_ = name;
    emit sideInit();
}

QString ChessGame::returnPlayerName(){
    return playerName_;
}
QString ChessGame::returnOpponentPlayerName(){
    return opponentPlayerName_;
}







void ChessGame::clickCell(int row, int col){
    // 点击处理

    if(!localTurn()) return;
    if(mode_ == NoMode) return;

    const int pieceId = getPieceId(row, col);

    click(pieceId, row, col);
}

void ChessGame::clearBoard(){
    // 清空棋盘
    resetState();

    emit piecesChanged();
    emit gameOverChanged();
    emit checkMessageChanged();
    emit possibleMovesChanged();
    emit lastMoveChanged();
    emit modeChanged();
    emit sideInit();
    emit turnChanged();
}
void ChessGame::startReplayGame(QString endGameid, QString endGamename,QString mode, bool side){
    resetState();
    if(mode == "Ai对战"){
        endGameId_ = endGameid;
        endGameText_ = endGamename;
        mode_ = AiMode;
    }


    loadPieces(side);

    emit piecesChanged();
    emit modeChanged();
}



void ChessGame::replayMove(int frow, int fcol, int trow, int tcol, int moveid, int killid, bool emitSignal){
    if(killid != -1){
        pieces_[killid].dead = true;
    }

    pieces_[moveid].row = trow;
    pieces_[moveid].col = tcol;

    if(emitSignal) {
        // emitSignal，用于标记是否多次移动，用于跳动进度条
        emit piecesChanged();
    }
}
void ChessGame::replaybackMove(int frow, int fcol, int trow, int tcol, int moveid, int killid, bool emitSignal){
    if(killid != -1){
        pieces_[killid].dead = false;
    }
    pieces_[moveid].row = frow;
    pieces_[moveid].col = fcol;

    if(emitSignal) emit piecesChanged();
}





void ChessGame::startAiGame(){
    // 开始人机对战
    resetState();
    mode_ = AiMode;
    side_ = true;
    gameBegin_ = true;
    endGameId_ = QString("new");
    time_ = QDateTime::currentDateTime();
    loadPieces(true);





    emit piecesChanged();
    emit checkMessageChanged();
    emit possibleMovesChanged();
    emit lastMoveChanged();
    emit modeChanged();
    emit sideInit();
    emit turnChanged();
    emit gameOverChanged();
    emit openMusic();
}

void ChessGame::startNetworkGame(bool sideIsRed){
    // 开始网络对战
    resetState();
    mode_ = NetMode;
    side_ = sideIsRed;
    gameBegin_ = true;
    endGameId_ = QString("new");
    time_ = QDateTime::currentDateTime();
    loadPieces(sideIsRed);


    emit piecesChanged();
    emit checkMessageChanged();
    emit possibleMovesChanged();
    emit lastMoveChanged();
    emit modeChanged();
    emit sideInit();
    emit turnChanged();
    emit gameOverChanged();
    emit openMusic();
}

void ChessGame::PlayerRemoteMove(int fromRow, int fromCol, int toRow, int toCol){
    if(gameOver_ || mode_ != NetMode) return;

    const int moveId = getPieceId(fromRow, fromCol);
    const int killId = getPieceId(toRow, toCol);
    selectedId_ = moveId;
    if(moveId == -1)return;
    if(!isMoveLegal(killId, toRow, toCol)) return;
    move(toRow, toCol, killId);
    selectedId_ = -1;
}

void ChessGame::AiEngineMove(int fromRow, int fromCol, int toRow, int toCol){
    if(gameOver_ || mode_ != AiMode) return;

    const int moveId = getPieceId(fromRow, fromCol);
    const int killId = getPieceId(toRow, toCol);
    selectedId_ = moveId;
    if(moveId == -1) return;
    if(!isMoveLegal(killId, toRow, toCol)) return;
    move(toRow, toCol, killId);
    selectedId_ = -1;
}

void ChessGame::undoLastStep(){
    // 悔棋

    if(!steps_.isEmpty()) undoStep();
    if(!steps_.isEmpty()) undoStep();
}
void ChessGame::opponentSurrender(){
    // 对方认输处理
    if(mode_ == NoMode || gameOver_) return;

    gameOver_ = true;
    gameOverText_ = !side_ ? QString("红方认输，黑方获胜") : QString("黑方认输，红方获胜");
    sendHistroy();

    emit aiThinkingChanged();
    emit gameOverChanged();
}

void ChessGame::surrender(){
    // 认输
    gameOver_ = true;
    aiThinking_ = false;
    gameOverText_ = turn_ ? QString("红方认输，黑方获胜") : QString("黑方认输，红方获胜");

    sendHistroy();

    emit aiThinkingChanged();
    emit gameOverChanged();
}




void ChessGame::resetState(){
    // 重置游戏状态
    qDeleteAll(steps_);
    steps_.clear();     // 清空步骤记录

    pieces_.clear();    // 棋子清空
    possibleMoves_.clear();
    lastMove_.clear();

    selectedId_ = -1;
    turn_ = true;
    side_ = true;
    turnCount_ = 1;
    redCheck_ = false;
    blackCheck_ = false;
    mode_ = NoMode;
    checkMessage_.clear();
    aiThinking_ = false;
    gameOverText_.clear();
    gameOver_ = false;
    gameBegin_ = false;
    endGameText_ = QString("新棋局");
    endGameId_ = QString();
    time_ = QDateTime();
    // playerName_ 和 opponentPlayerName_ 不在此处清空，
    // 因为 startNetworkGame() 在联机流程中最后调用，会清掉之前设置的己方名字
}

void ChessGame::loadPieces(bool rotateForRed){
    // 棋子初始化
    struct InitPiece{
        int row; int col; PieceType type;
    };

    InitPiece initPieces[16] = {
                                {0, 0, CHE}, {0, 1, MA}, {0, 2, XIANG}, {0, 3, SHI},
                                {0, 4, KING}, {0, 5, SHI}, {0, 6, XIANG}, {0, 7, MA},
                                {0, 8, CHE}, {2, 1, PAO}, {2, 7, PAO}, {3, 0, BING},
                                {3, 2, BING}, {3, 4, BING}, {3, 6, BING}, {3, 8, BING},
                                };

    pieces_.reserve(32);
    // 0~15为红   16~31为黑     默认上红下黑
    for(int id = 0; id < 32; ++id){
        Piece piece;
        piece.id = id;
        piece.dead = false;
        piece.red = id < 16;
        if(id < 16){
            piece.row = initPieces[id].row;
            piece.col = initPieces[id].col;
            piece.type = initPieces[id].type;
        }else{
            piece.row = 9 - initPieces[id - 16].row;
            piece.col = 8 - initPieces[id - 16].col;
            piece.type = initPieces[id - 16].type;
        }
        if(rotateForRed){
            rotatePiece(piece); // 反转棋盘
        }
        pieces_.append(piece);
    }

}
void ChessGame::rotatePiece(Piece& piece){
    // 反转棋子坐标
    piece.row = 9 - piece.row;
    piece.col = 8 - piece.col;
}

QString ChessGame::imageSource(const Piece& piece) const{
    // 根据类型返回棋子图片资源
    const QString color = piece.red ? QString("red") : QString("black");
    QString name;
    switch(piece.type){
    case KING: name = QString("KING"); break;
    case SHI: name = QString("SHI"); break;
    case XIANG: name = QString("XIANG"); break;
    case MA: name = QString("MA"); break;
    case CHE: name = QString("CHE"); break;
    case PAO: name = QString("PAO"); break;
    case BING: name = QString("BING"); break;
    }
    return QString("qrc:/images/%1%2.png").arg(color, name);
}








int ChessGame::getPieceId(int row, int col){
    // 根据行列获取棋子
    if (row < 0 || row >= 10 || col < 0 || col >= 9) return -1;

    for(const Piece& piece : pieces_){
        if(piece.dead) continue;
        if(piece.row == row && piece.col == col){
            return piece.id;
        }
    }
    return -1;
}

void ChessGame::click(int pieceId, int row, int col){
    if(selectedId_ == -1){
        trySelectPiece(pieceId);
        return;
    }

    if(selectedId_ == pieceId) return;
    qDebug()<<"已选择" << selectedId_ << "点击点" << pieceId;
    tryMovePiece(pieceId, row, col);

}

void ChessGame::trySelectPiece(int id){
    // 尝试选棋
    if(id == -1 || id < 0 || id > pieces_.size() || !canSelect(id)) return;
    if(id >= pieces_.size() || id < 0 ) return;

    possibleMoves_.clear();
    selectedId_ = id;
    findAllPossiblePos();

    emit possibleMovesChanged();
    emit piecesChanged();
}

bool ChessGame::canSelect(int id){
    // 判断该棋子是否和玩家阵营相同
    return turn_ == pieces_[id].red;
}


void ChessGame::tryMovePiece(int killId, int row, int col){
    if(sameColor(selectedId_, killId)){
        trySelectPiece(killId);
        return;
    }

    if(!isMoveLegal(killId, row, col)) return;

    move(row, col, killId);
}

bool ChessGame::sameColor(int id1, int id2){
    // 判断两个棋子同阵营
    if(id1 == -1 || id2 == -1) return false;
    return pieces_[id1].red == pieces_[id2].red;
}

bool ChessGame::isMoveLegal(int killId, int row, int col){
    // 棋子合法移动判断
    if(!canMove(killId, row, col)) return false;

    const int preRow = pieces_[selectedId_].row;
    const int preCol = pieces_[selectedId_].col;

    pieces_[selectedId_].row = row;
    pieces_[selectedId_].col = col;
    if(killId != -1){
        pieces_[killId].dead = true;
    }

    bool safe = !isChecked(pieces_[selectedId_].red);

    pieces_[selectedId_].row = preRow;
    pieces_[selectedId_].col = preCol;
    if(killId != -1){
        pieces_[killId].dead = false;
    }
    return safe;
}

bool ChessGame::canMove(int killId, int row, int col){
    // 移动规则
    switch(pieces_[selectedId_].type){
    case KING: return canMoveKing(row, col, killId);
    case SHI: return canMoveSHI(row, col);
    case XIANG: return canMoveXIANG(row, col);
    case MA: return canMoveMA(row, col);
    case CHE: return canMoveCHE(row, col);
    case PAO: return canMovePAO(row, col, killId);
    case BING: return canMoveBING(row, col);
    }
    return false;
}

bool ChessGame::canMoveKing(int row, int col, int killid){
    // 将帅移动规则
    const int frow = pieces_[selectedId_].row;
    const int fcol = pieces_[selectedId_].col;

    if(killid != -1 && pieces_[killid].type == KING && getPieceCountAtLine(frow, fcol, row, col) == 0){
        return true;
    }


    if(col < 3 || col > 5) return false;
    if(isBottonSide(selectedId_)){
        if(row < 7) return false;
    }else{
        if(row > 2) return false;
    }

    return relation(frow, fcol, row, col) == 1;
}
bool ChessGame::canMoveSHI(int row, int col){
    // 士移动规则
    const int frow = pieces_[selectedId_].row;
    const int fcol = pieces_[selectedId_].col;

    if(col < 3 || col > 5) return false;
    if(isBottonSide(selectedId_)){
        if(row < 7) return false;
    }else{
        if(row > 2) return false;
    }
    return relation(frow, fcol, row, col) == 3;
}
bool ChessGame::canMoveXIANG(int row, int col){
    // 象移动规则
    const int frow = pieces_[selectedId_].row;
    const int fcol = pieces_[selectedId_].col;
    if(relation(frow, fcol, row, col) != 8) return false;

    // 象眼
    const int eyeRow = (frow + row) / 2;
    const int eyeCol = (fcol + col) / 2;
    if(getPieceId(eyeRow, eyeCol) != -1) return false;

    if(isBottonSide(selectedId_)){
        if(row < 5) return false;
    }else{
        if(row > 4) return false;
    }
    return true;
}
bool ChessGame::canMoveMA(int row, int col){
    // 马移动规则
    const int frow = pieces_[selectedId_].row;
    const int fcol = pieces_[selectedId_].col;
    if(relation(frow, fcol, row, col) != 5) return false;
    if(qAbs(frow - row) == 5 || qAbs(fcol - col) == 5) return false;

    // 别马腿
    const int drow = row - frow;
    const int dcol = col - fcol;
    if(qAbs(drow) == 1){
        if(dcol > 0){
            if(getPieceId(frow, fcol+1) != -1) return false;
        }else{
            if(getPieceId(frow, fcol-1) != -1) return false;
        }
    }else{
        if(drow > 0){
            if(getPieceId(frow+1, fcol) != -1) return false;
        }else{
            if(getPieceId(frow-1, fcol) != -1) return false;
        }
    }
    return true;
}
bool ChessGame::canMoveCHE(int row, int col){
    // 车移动规则
    const int frow = pieces_[selectedId_].row;
    const int fcol = pieces_[selectedId_].col;

    return getPieceCountAtLine(frow, fcol, row, col) == 0;
}
bool ChessGame::canMovePAO(int row, int col, int killid){
    // 炮移动规则
    const int frow = pieces_[selectedId_].row;
    const int fcol = pieces_[selectedId_].col;
    if(killid == -1) return getPieceCountAtLine(frow, fcol, row, col) == 0;

    return getPieceCountAtLine(frow, fcol, row, col) == 1;
}
bool ChessGame::canMoveBING(int row, int col){
    // 兵移动规则
    const int frow = pieces_[selectedId_].row;
    const int fcol = pieces_[selectedId_].col;

    if(relation(frow, fcol, row, col) != 1) return false;

    // 不能后退，过河左右移动
    const int drow = row - frow;
    const int dcol = col - fcol;

    if(isBottonSide(selectedId_)){
        if(drow > 0) return false;
        if(frow > 4){
            if(dcol != 0) return false;
        }
    }else{
        if(drow < 0) return false;
        if(frow < 5){
            if(dcol != 0) return false;
        }
    }

    return true;
}


bool ChessGame::isBottonSide(int pieceId){
    // 是否为底部玩家
    return pieces_[pieceId].red == side_;
}
int ChessGame::getPieceCountAtLine(int frow, int fcol, int trow, int tcol){
    // 亮点之间的直线上，除去首尾一共有多少棋子
    if(frow != trow && fcol != tcol) return -1;
    if(frow == trow && fcol == tcol) return -1;

    int count = 0;
    if(fcol == tcol){
        const int maxRow = qMax(frow, trow);
        const int minRow = qMin(frow, trow);
        for(int i = minRow + 1; i < maxRow; ++i){
            if(getPieceId(i, fcol) != -1) count++;
        }
        return count;
    }

    const int maxCol = qMax(fcol, tcol);
    const int minCol = qMin(fcol, tcol);
    for(int i = minCol + 1; i< maxCol; ++i){
        if(getPieceId(frow, i) != -1) count++;
    }
    return count;
}

int ChessGame::relation(int frow, int fcol, int trow, int tcol){
    // 起始坐标和移动坐标之间的公式
    int drow = qAbs(frow - trow);
    int dcol = qAbs(fcol - tcol);
    return drow*dcol + drow + dcol;
}



bool ChessGame::isAttacked(int row, int col){
    // (row, col点上的棋子是否会受到对方棋子的攻击)

    const int attackId = getPieceId(row, col);
    if(attackId == -1) return false;
    const bool antiSide = !pieces_[attackId].red;
    const int preSelectId = selectedId_;

    for(const Piece& piece: pieces_){
        if(piece.dead || piece.red != antiSide) continue;
        selectedId_ = piece.id;
        if(canMove(attackId, row, col)){
            selectedId_ = preSelectId;
            return true;
        }
        selectedId_ = preSelectId;
    }
    return false;
}

bool ChessGame::isChecked(bool side){
    // side阵营的将帅是否被将军
    int kingId = -1;
    for(const Piece& piece: pieces_){
        if(piece.dead) continue;
        if(piece.type == KING && piece.red == side){
            kingId = piece.id;
            break;
        }
    }
    return isAttacked(pieces_[kingId].row, pieces_[kingId].col);
}

void ChessGame::move(int row, int col, int killid){
    // 移动处理
    const int fromRow = pieces_[selectedId_].row;
    const int fromCol = pieces_[selectedId_].col;

    saveStep(fromRow, fromCol, row, col, selectedId_, killid);

    lastMove_["fromRow"] = fromRow;
    lastMove_["fromCol"] = fromCol;
    lastMove_["toRow"] = row;
    lastMove_["toCol"] = col;
    killPiece(killid);
    movePiece(row, col);
    selectedId_ = -1;
    possibleMoves_.clear();
    if(turn_ == true){
        turnCount_++;
    }
    if(mode_ == NetMode && turn_ != side_){
        emit sendMove(fromRow, fromCol, row, col);
    }

    updateCheckState();
    if(!updataGameOverState() && mode_ == AiMode){
        aiThinking_ = !aiThinking_;
        if(turn_ != true){
            qDebug()<<"发送FEN";
            emit aiMoveRequested(generateFEN());
        }
        emit aiThinkingChanged();
    }

    emit possibleMovesChanged();
    emit piecesChanged();
    emit lastMoveChanged();
    emit checkMessageChanged();
    emit pieceSound();
    emit turnChanged();
}

void ChessGame::killPiece(int killid){
    // 杀死棋子
    if(killid != -1){
        qDebug()<< killid << "被吃";
        pieces_[killid].dead = true;
    }
}




void ChessGame::movePiece(int row, int col){
    // 移动棋子
    pieces_[selectedId_].row = row;
    pieces_[selectedId_].col = col;

    turn_ = !turn_;
}

void ChessGame::updateCheckState(){
    // 检查将军状态
    redCheck_ = isChecked(true);
    blackCheck_ = isChecked(false);

    if(turn_){
        checkMessage_ = redCheck_ ? QString("红方被将军") : QString();
    }else{
        checkMessage_ = blackCheck_ ? QString("黑方被将军") : QString();
    }

    if(redCheck_ || blackCheck_) emit checkSound();
}

bool ChessGame::hasAnyLegalMove(bool side){
    // side阵营还有没有合法走法
    for(const Piece& piece: pieces_){
        if(piece.dead || piece.red != side) continue;
        for(int row = 0; row < 10; row++){
            for(int col = 0; col < 9; col++){
                int killid = getPieceId(row, col);
                if(killid != -1 && sameColor(piece.id, killid)) continue;
                const int preSelectId = selectedId_;
                selectedId_ = piece.id;
                if(isMoveLegal(killid, row, col)){
                    selectedId_ = preSelectId;
                    return true;
                }
                selectedId_ = preSelectId;
            }
        }
    }
    return false;
}

bool ChessGame::updataGameOverState(){
    // 检查游戏是否结束
    if(hasAnyLegalMove(turn_)){
        return false;
    }

    bool checked = turn_ ? redCheck_ : blackCheck_;
    if(turn_){
        gameOverText_ = checked ? QString("红方被将死，黑方获胜")
                                : QString("红方无合法走法，黑方获胜");
    }else{
        gameOverText_ = checked ? QString("黑方被将死，红方获胜")
                                : QString("黑方无合法走法，红方获胜");
    }
    gameOver_ = true;
    gameBegin_ = false;
    sendHistroy();

    emit gameOverChanged();
    emit closeMusic();
    return true;
}

void ChessGame::findAllPossiblePos(){
    // 找到已选择棋子所有能移动的点位
    for(int row = 0; row<10; ++row){
        for(int col = 0; col<9; ++col){
            int killid = getPieceId(row, col);
            if(killid != -1 && sameColor(selectedId_, killid)) continue;
            if(isMoveLegal(killid, row, col)){
                possibleMoves_.append(QPoint(row, col));
            }
        }
    }
}

void ChessGame::saveStep(int fromRow, int fromCol, int toRow, int toCol, int selectId, int killId){
    // 保存移动
    steps_.append(new Step(fromRow, fromCol, toRow, toCol, selectId, killId));
}

void ChessGame::undoStep(){
    // 悔棋
    if(turn_){
        if(turnCount_ != 1){
            --turnCount_;
        }
    }
    if(turnCount_ == 1){
        turn_ = true;
    }

    lastMove_.clear();
    possibleMoves_.clear();

    Step* step = steps_.last();
    steps_.removeLast();

    const int fromRow = step->getFrow();
    const int fromCol = step->getFcol();
    const int selectid = step->getMoveid();
    const int killid = step->getKillid();
    pieces_[selectid].row = fromRow;
    pieces_[selectid].col = fromCol;
    if(killid != -1){
        pieces_[killid].dead = false;
    }
    updateCheckState();

    emit piecesChanged();
    emit possibleMovesChanged();
    emit lastMoveChanged();
    emit turnChanged();
    emit checkMessageChanged();
}


void ChessGame::loadEndGame(QJsonObject object){
    // 加载残局文件

    QString name = object.value("name").toString();
    QString id = object.value("id").toString();

    QJsonObject boardObj = object["borad"].toObject();
    for(auto id = boardObj.begin(); id!=boardObj.end(); id++){

        int P_id = id.key().toInt();    // 键
        if(P_id<0 || P_id>pieces_.size()) continue;

        QJsonValue value = id.value();  // 值

        bool dead = value[0].toBool();
        pieces_[P_id].dead = !dead;
        if(!dead) continue;

        QString rowcols = value[1].toString();
        pieces_[P_id].row = rowcols[0].digitValue();
        pieces_[P_id].col = rowcols[1].digitValue();
    }

    endGameText_ = name;
    endGameId_ = id;

    emit piecesChanged();
    emit modeChanged();
}

void ChessGame::sendHistroy(){
    // 发送关于历史战绩
    if(!gameOver_ && gameBegin_){
        if(mode_ == AiMode){
            qDebug()<<"记录";
            emit saveBattle(steps_, time_, 0, endGameId_, endGameText_, QString("玩家"), QString("AI"), side_, static_cast<int>(Disconnect));
        }
        if(mode_ == NetMode){
            qDebug()<<"记录";
            emit saveBattle(steps_, time_, 1, endGameId_, endGameText_, playerName_, opponentPlayerName_, side_, static_cast<int>(Disconnect));
        }
        return;
    }

    if(mode_ == AiMode){
        qDebug()<<"记录";
        if(turn_ == side_){
            emit saveBattle(steps_, time_, 0, endGameId_, endGameText_, QString("玩家"), QString("AI"), side_, static_cast<int>(Lost));
        }else{
            emit saveBattle(steps_, time_, 0, endGameId_, endGameText_, QString("玩家"), QString("AI"), side_, static_cast<int>(Win));
        }
    }

    if(mode_ == NetMode){
        qDebug()<<"记录";
        if(turn_ == side_){
            emit saveBattle(steps_, time_, 1, endGameId_, endGameText_, playerName_, opponentPlayerName_, side_, static_cast<int>(Lost));
        }else{
            emit saveBattle(steps_, time_, 1, endGameId_, endGameText_, playerName_, opponentPlayerName_, side_, static_cast<int>(Win));
        }
    }
}

QString ChessGame::generateFEN(){
    // 引擎读取当前棋局的字符串
    QString fen;
    for (int row = 0; row < 10; ++row) {
        int empty = 0;
        for (int col = 0; col < 9; ++col) {
            int id = getPieceId(row, col);
            if (id == -1) {
                ++empty;
                continue;
            }

            if (empty > 0) {
                fen += QString::number(empty);
                empty = 0;
            }

            char ch = ' ';
            switch (pieces_[id].type) {
            case KING: ch = 'k'; break;
            case SHI: ch = 'a'; break;
            case XIANG: ch = 'b'; break;
            case MA: ch = 'n'; break;
            case CHE: ch = 'r'; break;
            case PAO: ch = 'c'; break;
            case BING: ch = 'p'; break;
            }

            if (pieces_[id].red) {
                ch = static_cast<char>(ch - 'a' + 'A');
            }
            fen += QChar(ch);
        }
        if (empty > 0) {
            fen += QString::number(empty);
        }
        if (row < 9) {
            fen += '/';
        }
    }
    fen += turn_ ? QStringLiteral(" w - - 0 1") : QStringLiteral(" b - - 0 1");
    return fen;
}