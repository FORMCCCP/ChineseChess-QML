import QtQuick

Image{
    id: piece
    property bool animationEnabled: true

    visible: false
    width: gamePage.pieceSize
    height: gamePage.pieceSize


    Behavior on x{
        enabled: piece.animationEnabled
        NumberAnimation{
            duration: 150
            easing.type: Easing.OutCubic
        }
    }
    Behavior on y{
        enabled: piece.animationEnabled
        NumberAnimation{
            duration: 150
            easing.type: Easing.OutCubic
        }
    }

}