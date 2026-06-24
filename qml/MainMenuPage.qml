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

    ColumnLayout{
        anchors.centerIn: parent
        spacing: 20

        Label{
            Layout.alignment: Qt.AlignHCenter
            text: "中国象棋"
            font{
                pixelSize: mainWindow.width / 16
                bold: true
            }
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment:  Text.AlignVCenter
            width: mainWindow.width / 4
        }

        Button{
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredHeight: mainWindow.height / 14
            Layout.preferredWidth: mainWindow.width / 5
            text: "人机对战"
            onClicked: aiGamesChoice.open()

            font.pixelSize: mainWindow.width / 45
            background: Rectangle{
                radius: 18
                color: parent.hovered ? "#5b3711" : "#cd8941"
                border.color: "#2d1802"
                border.width: 2
            }
        }

        Button{
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredHeight: mainWindow.height / 14
            Layout.preferredWidth: mainWindow.width / 5
            text: "网络对战"
            onClicked: appController.showNetMenu()

            font.pixelSize: mainWindow.width / 45
            background: Rectangle{
                radius: 18
                color: parent.hovered ? "#5b3711" : "#cd8941"
                border.color: "#2d1802"
                border.width: 2
            }
        }


        RowLayout{
            Layout.alignment: Qt.AlignHCenter
            Button{
                Layout.alignment: Qt.AlignHCenter
                Layout.preferredHeight: mainWindow.height / 14
                Layout.preferredWidth: mainWindow.width / 7
                text: "离开游戏"
                onClicked: Qt.quit()


                contentItem: Text{
                    text: parent.text
                    color: "red"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: mainWindow.width / 45
                }

                background: Rectangle{
                    radius: 18
                    color: parent.hovered ? "#5b3711" : "#cd8941"
                    border.color: "#2d1802"
                    border.width: 2
                }
            }

            Button{
                // Layout.alignment: Qt.AlignHCenter
                Layout.preferredHeight: mainWindow.height / 14
                Layout.preferredWidth: mainWindow.width / 16
                text: "战绩"
                onClicked: appController.showHisMenu()


                contentItem: Text{
                    text: parent.text
                    color: "white"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.pixelSize: mainWindow.width / 45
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






    Popup{
        id: aiGamesChoice
        anchors.centerIn: parent
        closePolicy: Popup.NoAutoClose
        width: mainWindow.width / 4
        height: width / 2 * 3
        background: Rectangle{
            gradient: Gradient{
                GradientStop{ position: 0.0; color: "#af5b00" }
                GradientStop{ position: 1.0; color: "#f0dfbd" }
            }
            radius: 12
            border.width: 2
            border.color: "black"
        }

        ColumnLayout{
            spacing: 10
            anchors.fill: parent

            RowLayout{
                spacing: 12
                Item{
                    Layout.fillWidth: true
                }

                Label{
                    id: closeLabel
                    text: "X"
                    font.bold: true
                    font.pixelSize: aiGamesChoice.width / 8
                    color: "red"

                    HoverHandler{
                        id: hoverHandlerId
                        cursorShape: Qt.PointingHandCursor
                        onHoveredChanged: closeLabel.color = hovered ? "#370000" : "red"
                    }

                    TapHandler{
                        onTapped: aiGamesChoice.close();
                    }
                }
            }


            Button{
                id: newGameId
                Layout.alignment: Qt.AlignHCenter
                text: "全新棋局"
                font.pixelSize: Layout.preferredHeight / 2
                Layout.preferredHeight: aiGamesChoice.height / 10
                Layout.preferredWidth: height * 4
                background: Rectangle{
                    color: parent.hovered ? "#813d06" : "#935100"
                    radius: 10
                }

                onClicked: {
                    appController.startAiGame()
                    aiGamesChoice.close()
                }
            }
            ListView{
                id: endgames
                Layout.fillHeight: true
                Layout.fillWidth: true
                clip: true

                spacing: 8
                model: appController.endGames
                delegate: Rectangle{

                    Label{
                        anchors.centerIn: parent
                        text: modelData.name
                        font.pixelSize: newGameId.font.pixelSize
                        verticalAlignment: Text.AlignVCenter
                    }

                    anchors.horizontalCenter: parent.horizontalCenter

                    width: newGameId.Layout.preferredWidth
                    height: newGameId.Layout.preferredHeight
                    color: "#935100"
                    radius: 10

                    HoverHandler{
                        id: hoverHandlerids
                        onHoveredChanged: parent.color = hoverHandlerids.hovered  ? "#813d06" : "#935100"
                    }

                    TapHandler{
                        onTapped: {
                            appController.startAiGame()
                            appController.loadEndGame(modelData.id)
                            aiGamesChoice.close();
                        }
                    }

                }
            }
        }


    }
}
