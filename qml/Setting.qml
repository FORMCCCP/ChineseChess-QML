import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Popup{

    background: Rectangle{
        radius: 20
        gradient: Gradient{
            GradientStop{ position: 0.0; color: "#ffb03e" }
            GradientStop{ position: 1.0; color: "#804c00" }
        }
    }

    enter: Transition {
        NumberAnimation{
            property: "opacity"
            from: 0.0
            to: 1.0
            duration: 200
        }
    }

    exit: Transition {
        NumberAnimation{
            property: "opacity"
            from: 1.0
            to: 0.0
            duration: 200
        }
    }


    ColumnLayout{
        anchors.centerIn: parent
        spacing: 24

        Button{
            text: "返回游戏"
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            onClicked: close()
            background: Rectangle{
                color: parent.hovered ? "#875d3a" : "#4e3723"
                radius: 20
                border.color: "#2c1c0d"
                border.width: 2
            }
        }

        Button{
            text: "返回菜单"
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            onClicked: {
                close()
                appController.showMainMenu()
            }
            background: Rectangle{
                color: parent.hovered ? "#875d3a" : "#4e3723"
                radius: 20
                border.color: "#2c1c0d"
                border.width: 2
            }
        }

        RowLayout{
            spacing: 5
            Label{
                text: "音效"
                font.pixelSize: 14
            }
            Item{
                Layout.fillWidth: true
            }

            Slider{
                id: soundVolumeSlider
                Layout.preferredWidth: backMusicSlider.width
                from: 0.0
                to: 1.0
                value: 0.8

                onMoved: soundId.soundVolunme = value
                onValueChanged: {
                    if(pressed){
                        soundId.soundVolunme = value
                    }
                }

            }
        }
        RowLayout{
            spacing: 10
            Label{
                text: "背景音乐"
                font.pixelSize: 14
            }

            Slider{
                id: backMusicSlider
                Layout.fillWidth: true
                from: 0.0
                to: 1.0
                value: 0.8
                onMoved: soundId.musicVolunme = value
                onValueChanged: {
                    if(pressed){
                        soundId.musicVolunme = value
                    }
                }

            }
        }
    }
}
