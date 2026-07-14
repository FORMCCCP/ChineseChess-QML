#pragma once

enum MessageType{
    CHESS_INIT,CHESS_MOVE,CHESS_SURRENDER,CHESS_UNDO_REQUEST,CHESS_UNDO_RESPONSE,
};

enum DialogTypes{
    NoDialog,
    ConfirmUndoDialog,
    UndoRequestDialog,
    InfoDialog,
    SurdderDialog,
    DisConnectDialog,
};

