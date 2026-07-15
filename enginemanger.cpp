#include "enginemanger.h"
#include <QCoreApplication>
#include <QDebug>

EngineManger::EngineManger(QObject* parent)
    : QObject(parent)
{}

EngineManger::~EngineManger()
{
    delete process_;
}
void EngineManger::sendCommand(QString command)
{
    // 发送指令
    if (!process_ || process_->state() != QProcess::Running) return;
    process_->write((command + "\n").toUtf8());
}

bool EngineManger::start()
{
    // 启动引擎
    if (process_ && process_->state() == QProcess::Running) { return true; }
    process_ = new QProcess(this);

    QString engineDir = QCoreApplication::applicationDirPath() + "/engine";
    QString enginePath_Linux = engineDir + "/pikafish-Linux";

    process_->setWorkingDirectory(engineDir);
    connect(process_, &QProcess::readyReadStandardOutput, this, &EngineManger::readOutPut);

    process_->start(enginePath_Linux);

    if (process_->waitForStarted(2000)) {
        sendCommand("uci");
        sendCommand("isready");
        return true;
    }
    QString enginePath_Windows = engineDir + "/pikafish-Windows.exe";
    process_->start(enginePath_Windows);

    if (process_->waitForStarted(2000)) {
        sendCommand("uci");
        sendCommand("isready");
        return true;
    }
    process_->deleteLater();
    process_ = nullptr;
    return false;
}

void EngineManger::stop(){
    // 停止引擎
    if(!process_) return;

    if(process_->state() == QProcess::Running){
        sendCommand("quit");
        process_->waitForFinished(500);
    }
    process_->deleteLater();
    process_ = nullptr;
}

bool EngineManger::requestBestMove(const QString &fen){
    // 读取fen图
    if(!start()) return false;
    qDebug()<< "引擎启动成功  " + fen;
    sendCommand("position fen " + fen);
    sendCommand("go movetime 2000");
    return true;
}

void EngineManger::readOutPut(){
    // 读取返回的最佳棋步
    if(!process_) return;
    while(process_->canReadLine()){
        QString line = QString::fromUtf8(process_->readLine());
        if(!line.startsWith("bestmove")) continue; // 检查前缀

        const QStringList parts = line.split(' ', Qt::SkipEmptyParts);  // 按' '分割字符串
        if(parts.size() < 2) continue;

        const QString move = parts[1];
        if(move == "none" || move == "(none)" || move.size() < 4) continue;

        qDebug() << move;
        const int fCol = move[0].toLatin1() - 'a';
        const int fRow = 9 - move[1].digitValue();
        const int tCol = move[2].toLatin1() - 'a';
        const int tRow = 9 - move[3].digitValue();
        qDebug()<<fCol<<fRow<<tCol<<tRow;
        emit bestMove(fRow, fCol, tRow, tCol);
    }
}