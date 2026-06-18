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
            spacing: 10
            Text{
                text: "音效"
            }

            Slider{
                id: soundVolumeSlider
                Layout.fillWidth: true
                from: 0.0
                to: 1.0
                value: 0.7

                onMoved: soundId.moveSoundVolume = value
                onValueChanged: {
                    if(pressed){
                        soundId.moveSoundVolume = value
                    }
                }

            }
        }
    }
}
