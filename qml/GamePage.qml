import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item{
    id: gamePage

    readonly property int boardOffsetX: 78  // 棋盘x轴偏移
    readonly property int boardOffsetY: 68  // 棋盘y轴偏移
    readonly property int cellSize: 63      // 格子大小
    readonly property int lowerOffset: 8    // 过河偏移
    readonly property int pieceSize: 70     // 棋子大小


    // 行列转换成像素坐标
    function posX(col){
        return boardOffsetX + cellSize * col
    }
    function posY(row){
        return row > 4 ? boardOffsetY + lowerOffset + cellSize * row
                       : boardOffsetY + cellSize * row
    }

    // 像素坐标转换成行列坐标交点
    function locateCell(x, y){
       for(let row = 0; row < 10; ++row){
           for(let col = 0; col < 9; ++col){
               const dx = x - posX(col)
               const dy = y - posY(row)
               if(dx * dx + dy * dy <= (cellSize * cellSize) / 4){
                   return {Row: row, Col: col}
               }
           }
       }
       return null
    }


    Rectangle{
        anchors.fill: parent
        color: "#caa173"
    }


    RowLayout{
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16


        Item{
            // 棋盘部分
            id: boardId
            Layout.preferredWidth: 649
            Layout.fillHeight: true


            Image{
                // 棋盘图片
                anchors.fill: parent
                source: "qrc:/images/board.png"
                fillMode: Image.PreserveAspectFit
            }


            Repeater{
                id: pieceContainer
                model: 32

                delegate: Image{
                    visible: false
                    width: games.pieceSize
                    height: games.pieceSize


                    Behavior on x{
                        NumberAnimation{
                            duration: 120
                            easing.type: Easing.OutCubic
                        }
                    }
                    Behavior on y{
                        NumberAnimation{
                            duration: 120
                            easing.type: Easing.OutCubic
                        }
                    }
                }

                function updatePieces(){
                    // 更新棋子函数
                    const pieces = games.pieces
                    if (pieces.length === 0) {
                            // 棋盘清空时，隐藏所有棋子
                            for(let m = 0; m < pieceContainer.count; ++m){
                                const item = pieceContainer.itemAt(m)
                                if(item) item.visible = false
                            }
                            return
                        }
                    for(let i = 0; i < pieces.length; ++i){
                        const piece = pieces[i]
                        const item = pieceContainer.itemAt(piece.id)
                        if(item){
                            item.x = gamePage.posX(piece.col) - gamePage.pieceSize / 2
                            item.y = gamePage.posY(piece.row) - gamePage.pieceSize / 2
                            item.source = piece.imageSource
                            item.visible = !piece.dead
                            item.scale = piece.selected === piece.id ? 1.15 : 1.0
                        }
                    }
                }
            }


            Component.onCompleted: {
                pieceContainer.updatePieces()
            }

            Connections{
                target: games
                function onPiecesChanged() {pieceContainer.updatePieces()}
            }

            MouseArea{
                anchors.fill: parent
                onClicked: function(mouse){

                }
            }

        }



        Rectangle{
            // 右边UI
            id: ui
            Layout.fillHeight: true
            Layout.fillWidth: true
            radius: 18
            color: "#f0dfbd"
            border.width: 2
            border.color: "#8c6239"



            ColumnLayout{
                anchors.fill: parent
                anchors.margins: 18
                spacing: 12
            Label{
                // 游戏模式
                text: "游戏模式"
                font.pixelSize: 26
                font.bold: true
                color: "#3d2513"
            }
            RowLayout{
                spacing: 10
                Label{
                    // anchors.centerIn: parent.horizontalCenter
                    text: "当前执棋子: "
                    font.pixelSize: 20
                    color: "#3d2513"
                    Layout.alignment: Text.AlignHCenter | Text.AlignVCenter

                }
                Label{
                    text: "阵营"
                    font.pixelSize: 26
                    Layout.alignment: Text.AlignHCenter | Text.AlignVCenter
                }
            }
            Row{
                spacing: 10
                Label{
                    text: "我的阵营: "
                    font.pixelSize: 20
                     color: "#3d2513"
                }
                Label{
                    text: "未分配"
                    font.pixelSize: 20
                }
            }
            Label{
                text: "回合: "
                font.pixelSize: 20
                color: "#3d2513"
            }

            Label{
                visible: true
                text: "ai思考中"
                font.pixelSize: 20
                color: "#80461b"
            }

            Label{
                visible: true
                text: "将军提示"
                font.pixelSize: 28
                color: "#7a4900"
                wrapMode: Text.WordWrap
            }
            Item{
                Layout.fillHeight: true
            }

            Button{
                text: "悔棋"
                Layout.fillWidth: true
                Layout.preferredHeight: 30
                background: Rectangle{
                    color: parent.hovered ? "#875d3a" : "#4e3723"
                    radius: 15
                    border.color: "#2c1c0d"
                    border.width: 2
                }
            }
            Button{
                text: "认输"
                Layout.fillWidth: true
                Layout.preferredHeight: 30
                background: Rectangle{
                    color: parent.hovered ? "#875d3a" : "#4e3723"
                    radius: 15
                    border.color: "#2c1c0d"
                    border.width: 2
                }
            }
            Button{
                text: "返回菜单"
                Layout.fillWidth: true
                Layout.preferredHeight: 30
                onClicked: appController.showMainMenu()

                background: Rectangle{
                    color: parent.hovered ? "#875d3a" : "#4e3723"
                    radius: 15
                    border.color: "#2c1c0d"
                    border.width: 2
                    }
                }
            }
        }
    }
}
