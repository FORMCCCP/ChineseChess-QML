#include "chessgame.h"

ChessGame::ChessGame(QObject* parent)
    : QObject(parent)
{
    loadPieces(true); // 测试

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