import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {

    Rectangle{
        anchors.fill: parent
        color: "#caa173"
    }

    ColumnLayout{
        anchors.fill: parent
        anchors.margins: 20

        Label{
            Layout.alignment: Qt.AlignHCenter
            text: "历史战绩"
            font.bold: true
            font.pixelSize: mainWindow.width / 30
            color: "black"
        }
        Item{
            Layout.preferredHeight: mainWindow.width / 60
        }

        Rectangle{
            Layout.preferredWidth: mainWindow.width / 3 * 2
            Layout.fillHeight: true
            Layout.alignment: Qt.AlignHCenter
            radius: mainWindow.width / 60
            color: "#f0dfbd"
            border.width: mainWindow.width / 250
            border.color: "#352100"

            ListView{
                id: hisListViewID
                anchors.fill: parent
                anchors.margins: mainWindow.width / 140
                Layout.fillHeight: true
                Layout.preferredWidth: mainWindow.width / 2
                Layout.alignment: Qt.AlignHCenter
                clip: true
                model: appController.historyBattles



                function resultColor(result){
                    if(result === "胜利"){
                        return "#1b5e20"
                    }else if(result === "失败"){
                        return "#8b0000"
                    }else{
                        return "#0044fc"
                    }
                }

                delegate: Rectangle{

                    width: hisListViewID.width
                    height: mainWindow.width / 18
                    color: "#fdf5e6"
                    radius: mainWindow.width / 80
                    border.color: "#8c6239"
                    border.width: 2

                    RowLayout{
                        anchors.fill: parent
                        anchors.leftMargin: 12
                        anchors.rightMargin: 12
                        spacing: 10
                        ColumnLayout{

                            RowLayout{
                                Label{
                                    text: modelData.mode + ":"
                                    font.pixelSize: mainWindow.width / 55
                                    color: "#3d2513"
                                }
                                Label{
                                    visible: modelData.endGamename.length > 0
                                    text: modelData.endGamename
                                    font.pixelSize: mainWindow.width / 55
                                    color: "#5a3d1a"
                                }
                                Item{
                                    Layout.preferredWidth: mainWindow.width / 88
                                }

                                Label{
                                    text: modelData.red
                                    font.pixelSize: mainWindow.width / 55
                                    color: "#e70000"
                                }
                                Label{
                                    text: "vs"
                                    font.pixelSize: mainWindow.width / 60
                                    color: "#3d2513"
                                }
                                Label{
                                    text: modelData.black
                                    font.pixelSize: mainWindow.width / 55
                                    color: "#000000"
                                }
                            }
                            Label{
                                text: modelData.data
                                font.pixelSize: mainWindow.width / 72
                                color: "black"
                            }
                        }

                        Item{
                            Layout.fillWidth: true
                        }

                        Label{
                            text: modelData.result
                            font.pixelSize: mainWindow.width / 55
                            font.bold: true
                            color: hisListViewID.resultColor(modelData.result)
                        }



                        Label{
                            id: closeLabelid
                            text: "X"
                            font.bold: true
                            font.pixelSize: parent.width / 20
                            color: "red"

                            HoverHandler{
                                cursorShape: Qt.PointingHandCursor
                                onHoveredChanged: closeLabelid.color = hovered ? "#370000" : "red"
                            }

                            TapHandler{
                                onTapped: appController.deleteBattle(modelData.data)
                            }
                        }
                    }

                    TapHandler{
                        onDoubleTapped: {
                            appController.replayBattle(index, modelData.endGameid)
                        }
                    }
                }

                ScrollBar.vertical: ScrollBar {
                    policy: ScrollBar.AsNeeded
                }
            }
        }

        Button{
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: hisListViewID.width / 3
            Layout.preferredHeight: Layout.preferredWidth / 6

            text: "返回"
            onClicked: appController.showMainMenu()
            contentItem: Label{
                anchors.fill: parent
                verticalAlignment: Qt.AlignVCenter
                horizontalAlignment: Qt.AlignHCenter
                font.pixelSize: mainWindow.width / 60
                font.bold: true
                color: "#ffffff"
                text: parent.text
            }
            background: Rectangle{
                anchors.fill: parent
                radius: mainWindow.width / 5
                color: parent.hovered ? "#7c0000" : "#e60000"
                border.width: 2
                border.color: "#5a0000"
            }
        }
    }
}
