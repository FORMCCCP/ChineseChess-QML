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
        anchors.margins: 28
        spacing: 24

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
                        font.pixelSize: 28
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
            Layout.preferredWidth: 360
            Layout.fillHeight: true
            radius: 16
            color: "#f0dfbd"
            border.width: 2
            border.color: "#8c6239"

            ColumnLayout{
                anchors.fill: parent
                anchors.margins: 16
                spacing: 14

                Label{
                    text: "网络对战"
                    font.pixelSize: 28
                    font.bold: true
                    color: "#2f2115"
                }

                TextField{
                    // IP输入
                    id: ipField
                    text: "127.0.0.1"
                    color: "#ffffff"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 25
                    background: Rectangle{
                        radius: 12
                        color: "#313131"
                    }
                    placeholderText: "输入Ip地址"
                    placeholderTextColor: "#737373"
                }

                TextField{
                    // 端口输入
                    id: portField
                    color: "#ffffff"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 25
                    background: Rectangle{
                        radius: 12
                        color: "#313131"
                    }
                    placeholderText: "输入端口"
                    placeholderTextColor: "#737373"
                }

                Button{
                    text: "加入房间"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 30


                    background: Rectangle{
                        color: parent.hovered && parent.enabled ? "#875d3a" : "#4e3723"
                        radius: 10
                        border.color: "#2c1c0d"
                        border.width: 2
                    }
                }

                Item{
                    height: 20
                }

                TextField{
                    // 房间名输入
                    id: roomNameField
                    text: "默认房间名"
                    color: "#ffffff"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 25
                    background: Rectangle{
                        radius: 12
                        color: "#313131"
                    }
                    placeholderText: "输入房间名才能创建房间"
                    placeholderTextColor: "#737373"
                }

                Button{
                    text: "创建房间"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 30
                    enabled: roomNameField.text.length > 0


                    background: Rectangle{
                        color: parent.hovered ? "#875d3a" : "#4e3723"
                        radius: 10
                        border.color: "#2c1c0d"
                        border.width: 2
                    }
                }
                Item{
                    Layout.fillHeight: true
                }
                Button{
                    text: "返回"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 30
                    onClicked: appController.showMainMenu()
                    background: Rectangle{
                        color: parent.hovered ? "#875d3a" : "#4e3723"
                        radius: 10
                        border.color: "#2c1c0d"
                        border.width: 2
                    }
                }
            }
        }
    }
}