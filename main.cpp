#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "appcontroller.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    qmlRegisterType<AppController>("Chinese_Chess_Game", 1, 0, "AppController");

    engine.loadFromModule("Chinese_Chess_Game", "Main");

    return QGuiApplication::exec();
}
