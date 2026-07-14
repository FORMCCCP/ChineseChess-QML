#pragma once
#include <QObject>

class EngineManger : public QObject
{
    Q_OBJECT
public:
    explicit EngineManger(QObject* parent = nullptr);
};

