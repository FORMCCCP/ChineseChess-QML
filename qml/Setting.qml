import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Popup{


    background: Rectangle{
        radius: 20
        gradient: Gradient{
            GradientStop{ position: 0.0; color: "#ffb03e" }
            GradientStop{ position: 1.0; color: "#a8630f" }
        }
        border.width: 3
        border.color: "#321f08"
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
        anchors.margins: 12
        spacing: 24

        Label{
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignHCenter
            horizontalAlignment: Text.AlignHCenter
            text: "设 置"
            font.pixelSize: settingId.width / 7
            font.weight: Font.Black
            color: "#a35c26"

            style: Text.Outline
            styleColor: "black"


        }

        Button{
            text: "返回游戏"
            font.pixelSize: settingId.width / 18
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredHeight: settingId.height / 9
            Layout.preferredWidth: settingId.width / 6 * 5
            onClicked: close()
            background: Rectangle{
                color: parent.hovered ? "#875d3a" : "#4e3723"
                radius: settingId.width / 10
                border.color: "#2c1c0d"
                border.width: 2
            }
        }

        Button{
            text: "返回菜单"
            font.pixelSize: settingId.width / 18
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredHeight: settingId.height / 9
            Layout.preferredWidth: settingId.width / 6 * 5
            onClicked: {
                close()
                appController.showMainMenu()
            }
            background: Rectangle{
                color: parent.hovered ? "#875d3a" : "#4e3723"
                radius: settingId.width / 10
                border.color: "#2c1c0d"
                border.width: 2
            }
        }

        Item{
            Layout.preferredHeight: settingId.height / 10
        }

        RowLayout{
            spacing: 5
            Label{
                text: "音效"
                font.pixelSize: settingId.width / 22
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
                font.pixelSize: settingId.width / 22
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
