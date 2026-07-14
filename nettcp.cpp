#include "nettcp.h"

NetTcp::NetTcp(QObject* parent, AppController* controller)
    : QObject(parent)
    , controller_(controller)
{}
