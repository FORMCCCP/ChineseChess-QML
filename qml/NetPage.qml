import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: netPage

    Rectangle {
        anchors.fill: parent
        color: "#d3b184"
    }

    RowLayout{
        anchors.fill: parent
        anchors.margins: mainWindow.width / 80
        spacing: mainWindow.width / 70

        Rectangle{
            //左边
            Layout.fillHeight: true
            Layout.fillWidth: true
            radius: 16
            color: "#f0dfbd"
            border.width: 2
            border.color: "#8c6239"

            ColumnLayout{
                anchors.fill: parent
                anchors.margins: 18
                spacing: 12

                RowLayout{
                    // 标题
                    Label{
                        text: "局域网房间"
                        font.bold: true
                        font.pixelSize: mainWindow.width / 48
                        color: "#2f2115"
                    }
                }

                Rectangle{
                    // 房间列表
                    Layout.fillHeight: true
                    Layout.fillWidth: true
                    radius: 12
                    color: "#f8edd4"
                    border.width: 2
                    border.color: "#b38a5d"
                }

            }
        }

        Rectangle{
            //右边
            Layout.preferredWidth: mainWindow.width / 3
            Layout.fillHeight: true
            radius: 16
            color: "#f0dfbd"
            border.width: 2
            border.color: "#8c6239"
            clip: true

            ColumnLayout{
                anchors.fill: parent
                anchors.margins: 16
                spacing: 14

                Label{
                    text: "网络对战"
                    font.pixelSize: mainWindow.width / 50
                    font.bold: true
                    color: "#2f2115"
                }

                TextField{
                    // IP输入
                    id: ipField
                    text: "127.0.0.1"
                    color: "#ffffff"
                    Layout.fillWidth: true
                    Layout.preferredHeight: mainWindow.width / 48
                    leftPadding: 10
                    background: Rectangle{
                        radius: mainWindow.width / 80
                        color: "#313131"
                    }
                    placeholderText: "输入Ip地址"
                    placeholderTextColor: "#737373"
                    font.pixelSize: mainWindow.width / 68
                }

                TextField{
                    // 端口输入
                    id: portField
                    color: "#ffffff"
                    Layout.fillWidth: true
                    Layout.preferredHeight: mainWindow.width / 48
                    leftPadding: 10
                    background: Rectangle{
                        radius: mainWindow.width / 48
                        color: "#313131"
                    }
                    placeholderText: "输入端口"
                    placeholderTextColor: "#737373"
                    font.pixelSize: mainWindow.width / 68
                }

                Button{
                    text: "加入房间"
                    font.pixelSize: mainWindow.width / 54
                    Layout.fillWidth: true
                    Layout.preferredHeight: mainWindow.width / 42
                    enabled: playerNameField.text.length > 0
                    onClicked: appController.joinNetworkGame(ipField.text, Number(portField.text), playerNameField.text)


                    background: Rectangle{
                        color: parent.hovered && parent.enabled ? "#875d3a" : "#4e3723"
                        radius: mainWindow.width / 54
                        border.color: "#2c1c0d"
                        border.width: 2
                    }
                }

                Item{
                    height: mainWindow.width / 66
                }

                TextField{
                    // 房间名输入
                    id: roomNameField
                    text: "默认房间名"
                    color: "#ffffff"
                    Layout.fillWidth: true
                    Layout.preferredHeight: mainWindow.width / 48
                    leftPadding: 10
                    background: Rectangle{
                        radius: mainWindow.width / 48
                        color: "#313131"
                    }
                    placeholderText: "输入房间名才能创建房间"
                    placeholderTextColor: "#737373"
                    font.pixelSize: mainWindow.width / 68
                }

                Button{
                    text: "创建房间"
                    font.pixelSize: mainWindow.width / 54
                    Layout.fillWidth: true
                    Layout.preferredHeight: mainWindow.width / 42
                    enabled: roomNameField.text.length > 0 && playerNameField.text.length > 0
                    onClicked: appController.hostNetworkGame(roomNameField.text, playerNameField.text)

                    background: Rectangle{
                        color: parent.hovered ? "#875d3a" : "#4e3723"
                        radius: mainWindow.width / 54
                        border.color: "#2c1c0d"
                        border.width: 2
                    }
                }



                TextField{
                    // 玩家名输入
                    id: playerNameField
                    color: "#ffffff"
                    Layout.fillWidth: true
                    Layout.preferredHeight: mainWindow.width / 48
                    leftPadding: 10
                    background: Rectangle{
                        radius: mainWindow.width / 48
                        color: "#313131"
                    }
                    placeholderText: "输入玩家名才能创建房间/加入房间"
                    placeholderTextColor: "#737373"
                    font.pixelSize: mainWindow.width / 68
                }


                Item{
                    Layout.fillHeight: true
                }
                Button{
                    text: "返回"
                    font.pixelSize: mainWindow.width / 54
                    Layout.fillWidth: true
                    Layout.preferredHeight: mainWindow.width / 42
                    onClicked: appController.showMainMenu()
                    background: Rectangle{
                        color: parent.hovered ? "#875d3a" : "#4e3723"
                        radius: mainWindow.width / 54
                        border.color: "#2c1c0d"
                        border.width: 2
                    }
                }
            }
        }
    }
}