#include "appcontroller.h"

AppController::AppController(QObject* parent)
    : QObject(parent)
{
    game_ = new ChessGame();

    page_ = MenuPage;
}
AppController::~AppController(){}

ChessGame* AppController::game(){
    return game_;
}

int AppController::pageIndex() const{
    return static_cast<int>(page_);
}


void AppController::showMainMenu(){
    page_ = MenuPage;
    emit pageChanged();
    emit game_->closeMusic();
}
void AppController::showNetMenu(){
    page_ = NetPage;
    emit pageChanged();
}
void AppController::startAiGame(){
    // 开始人机对战
    page_ = GamePage;
    emit pageChanged();

    game_->startAiGame();
}
void AppController::requestUndo(){
    if(!game_->localTurn()){
        return;
    }


    game_->undoLastStep();

}

void AppController::surconfirmeRender(){
    game_->surrender();
}