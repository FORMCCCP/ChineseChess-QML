#pragma once

enum MessageType{
    CHESS_INIT,CHESS_REINIT,CHESS_MOVE,CHESS_SURRENDER,CHESS_UNDO_REQUEST,CHESS_UNDO_RESPONSE,
};

enum DialogTypes{
    NoDialog,           // 无消息框
    ConfirmUndoDialog,  // 确认是否悔棋消息框
    UndoRequestDialog,  // 悔棋需求消息框
    InfoDialog,         // 提示消息框
    SurrenderDialog,    // 投降消息框
    DisConnectDialog,   // 断开连接消息框
};



