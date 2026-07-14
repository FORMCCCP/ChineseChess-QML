#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "roomdiscovery.h"
#include "roommodel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // 注册类型（以便 QML 中 import）
    qmlRegisterType<RoomDiscovery>("MyNetwork", 1, 0, "RoomDiscovery");
    qmlRegisterType<RoomModel>("MyNetwork", 1, 0, "RoomModel");

    QQmlApplicationEngine engine;

    // 也可以创建 C++ 实例并暴露为上下文属性，便于双向通信
    RoomModel model;
    RoomDiscovery discovery;
    discovery.setRoomModel(&model);

    engine.rootContext()->setContextProperty("roomModel", &model);
    engine.rootContext()->setContextProperty("roomDiscovery", &discovery);

    // ... 加载 QML 文件

    return app.exec();
}
