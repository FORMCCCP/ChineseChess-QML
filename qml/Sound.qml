import QtQuick
import QtMultimedia

Item {
    property alias pieceMoveSound : pieceMoveSoundId
    property alias checkSound : checkSoundId

    property real soundVolunme: 0.8


    SoundEffect{
        id: pieceMoveSoundId
        source: "qrc:/sound/pieceMoveSound.wav"
        volume: soundVolunme
    }

    SoundEffect{
        id: checkSoundId
        source: "qrc:/sound/checkSound.wav"
        volume: soundVolunme
    }
}
