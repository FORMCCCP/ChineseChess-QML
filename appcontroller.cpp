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
}
void AppController::showNetMenu(){
    page_ = NetPage;
    emit pageChanged();
}
