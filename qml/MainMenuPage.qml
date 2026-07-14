import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: mainMenuPage

    Rectangle{
        anchors.fill: parent
        gradient: Gradient{
            GradientStop{ position: 0.0; color: "#dfcda7" }
            GradientStop{ position: 1.0; color: "#bc8f5d" }
        }
    }

    Column{
        anchors.centerIn: parent
        spacing: 20

        Label{
            text: "中国象棋"
            font{
                pixelSize: 40
                bold: true
            }
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment:  Text.AlignVCenter
            width: 220
        }

        Button{
            width: 220
            height: 54
            text: "人机对战"


            font.pixelSize: 20
            background: Rectangle{
                radius: 18
                color: parent.hovered ? "#5b3711" : "#cd8941"
                border.color: "#2d1802"
                border.width: 2
            }
        }

        Button{
            width: 220
            height: 54
            text: "网络对战"
            onClicked: appController.showNetMenu()

            font.pixelSize: 20
            background: Rectangle{
                radius: 18
                color: parent.hovered ? "#5b3711" : "#cd8941"
                border.color: "#2d1802"
                border.width: 2
            }
        }

        Button{
            width: 220
            height: 54
            text: "离开游戏"
            onClicked: Qt.quit()


            contentItem: Text{
                text: parent.text
                color: "red"
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                font.pixelSize: 20
            }

            background: Rectangle{
                radius: 18
                color: parent.hovered ? "#5b3711" : "#cd8941"
                border.color: "#2d1802"
                border.width: 2
            }
        }
    }
}
