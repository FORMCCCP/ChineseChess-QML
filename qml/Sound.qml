import QtQuick
import QtMultimedia

Item {
    property alias pieceMoveSound : pieceMoveSoundId
    property alias moveSoundVolume : pieceMoveSoundId.volume


    SoundEffect{
        id: pieceMoveSoundId
        source: "qrc:/sound/pieceMoveSound.wav"
        volume: 0.8
    }
}
