import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Popup {

    anchors.centerIn: parent
    modal: true
    closePolicy: Popup.NoAutoClose
    visible: appController.dialogVisible
    width: mainWindow.width / 7 * 2
    height: mainWindow.height / (appController.dialogNeedsButton ? 5 : 6)

    background: Rectangle{
        radius: mainWindow.width / 34
        color: "#f8edd4"
        border.width: 2
        border.color: "#8c6239"
    }

    ColumnLayout{
        anchors.fill: parent
        anchors.margins: 18
        spacing: 18

        Row{
            spacing: 10

            Label{
                text: appController.dialogText
                wrapMode: Text.WordWrap
                font.pixelSize: mainWindow.width / 48
                horizontalAlignment: Text.AlignHCenter | Text.AlignVCenter
                color: "#3d2513"
            }

            Label{
                visible: appController.undoTimerCount >= 0
                text: appController.undoTimerCount
                font.pixelSize: mainWindow.width / 48
                color: "#3d2513"
            }

        }

        Label{
            visible: appController.tinyHintText.length > 0
            text: appController.tinyHintText
            font.pixelSize: mainWindow.width / 54
            color: "#3d2513"
        }

        RowLayout{
            Layout.alignment: Qt.AlignRight
            spacing: 10

            Button{
                visible: appController.rejectButton
                text: "拒绝"
                font.pixelSize: Layout.preferredWidth / 5
                Layout.preferredWidth: hintId.width / 5
                Layout.preferredHeight: Layout.preferredWidth / 6 * 2

                onClicked: {
                    appController.rejectDialog()
                }
                background: Rectangle{
                    color: parent.hovered ? "#3d2513" : "#844800"
                }
            }
            Button{
                visible: appController.acceptButton
                text: "确定"
                font.pixelSize: Layout.preferredWidth / 5
                Layout.preferredWidth: hintId.width / 5
                Layout.preferredHeight: Layout.preferredWidth / 6 * 2
                onClicked: {
                    appController.acceptDialog()
                }
                background: Rectangle{
                    color: parent.hovered ? "#3d2513" : "#844800"
                }
            }
        }
    }
}
