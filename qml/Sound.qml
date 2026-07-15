import QtQuick
import QtMultimedia

Item {
    property alias pieceMoveSound : pieceMoveSoundId
    property alias checkSound : checkSoundId
    property alias backMusic: backMusicId

    property real soundVolunme: 0.8
    property real musicVolunme: 0.8


    MediaPlayer{
        id: pieceMoveSoundId
        source: "qrc:/sound/pieceMoveSound.wav"
        audioOutput: AudioOutput {
            volume: soundVolunme
        }
    }

    MediaPlayer{
        id: checkSoundId
        source: "qrc:/sound/checkSound.wav"
        audioOutput: AudioOutput {
            volume: soundVolunme
        }
    }

    MediaPlayer{
        id: backMusicId
        source: "qrc:/sound/Lanlinwang.mp3"
        audioOutput: AudioOutput {
            volume: musicVolunme
        }
        loops: MediaPlayer.Infinite

    }
}
