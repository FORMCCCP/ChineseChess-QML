import QtQuick
import QtQuick.Controls
import QtQuick.Layouts


Item{
    id: gamePage

    property int boardOffsetX: 0  // 棋盘x轴偏移
    property int boardOffsetY: 0  // 棋盘y轴偏移
    property int cellSize: 0      // 格子大小
    property int lowerOffset: 0    // 过河偏移
    property int pieceSize: 0     // 棋子大小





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
        id: rowsId
        anchors.fill: parent
        anchors.margins: 16
        spacing: 16


        Item{
            // 棋盘部分
            id: boardId
            Layout.preferredWidth: mainWindow.width / 3 * 2
            Layout.fillHeight: true


            Image{
                // 棋盘图片
                id: board
                anchors.fill: parent
                source: "qrc:/images/board.png"
                fillMode: Image.PreserveAspectFit

                // 图片的在Image控件的坐标和实际宽高，而不是Image的
                property real imageX: 0
                property real imageY: 0
                property real imageWidth: 0
                property real imageHeight: 0


                // 宽高发生变化时触发
                onWidthChanged: updateBoarGeometry()
                onHeightChanged: updateBoarGeometry()
                onPaintedGeometryChanged: updateBoarGeometry()
                Component.onCompleted: updateBoarGeometry()


                function updateBoarGeometry() {
                    // 更新棋盘图片的坐标宽高
                    if (sourceSize.width === 0 || sourceSize.height === 0) return

                    // 计算缩放比例
                    imageWidth = paintedWidth
                    imageHeight = paintedHeight
                    imageX = (width - imageWidth) / 2
                    imageY = (height - imageHeight) / 2

                    // 触发更新
                    boardId.updateBoardMetrics()

                }

            }



            property bool animateEnable: true   // 动画启动标识

            function updateBoardMetrics() {
                // 更新棋盘相关属性
                boardId.animateEnable = false
                if (board.imageWidth > 0 && board.imageHeight > 0) {
                    boardOffsetX = board.imageX + board.imageWidth * 0.124
                    boardOffsetY = board.imageY + board.imageHeight * 0.0614
                    cellSize = board.imageWidth * 0.0967
                    lowerOffset = board.imageHeight * 0.0136
                    pieceSize = board.imageWidth * 0.1
                    // 强制刷新棋子位置
                    pieceContainer.updatePieces()
                }
                boardId.animateEnable = true
            }




            Repeater{
                id: pieceContainer
                model: 32

                delegate: PieceAnimation{
                    animationEnabled: boardId.animateEnable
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
                            item.scale = piece.selected === piece.id ? 1.17 : 1.0
                        }
                    }
                }
            }

            Canvas{
                // 绘制：可移动点位以及移动轨迹
                id: canvasPosId
                anchors.fill: parent

                onPaint:{
                    const ctx = getContext("2d")
                    ctx.clearRect(0, 0, width, height)

                    const move = games.lastMove
                    if(move.fromRow !== undefined){
                        const fx = gamePage.posX(move.fromCol)
                        const fy = gamePage.posY(move.fromRow)
                        const tx = gamePage.posX(move.toCol)
                        const ty = gamePage.posY(move.toRow)

                        let poss = mainWindow.width / 130

                        ctx.strokeStyle = "rgba(160, 160, 160, 0.85)"
                        ctx.lineWidth = poss
                        ctx.beginPath()
                        ctx.moveTo(fx, fy)
                        ctx.lineTo(tx, ty)
                        ctx.stroke()

                        ctx.fillStyle = "rgba(160, 160, 160, 1)"
                        ctx.beginPath()
                        ctx.arc(fx, fy, poss, 0, Math.PI * 2)
                        ctx.fill()


                        ctx.fillStyle = "rgba(160, 160, 160, 0.6)"
                        ctx.beginPath()
                        ctx.arc(tx, ty, poss, 0, Math.PI * 2)
                        ctx.fill()
                    }

                    const moves = games.possibleMove
                    ctx.fillStyle = "#f3dc4f"
                    for(let i=0; i<moves.length; ++i){
                        const point = moves[i]
                        ctx.beginPath()
                        ctx.arc(gamePage.posX(point.col), gamePage.posY(point.row), 10, 0, Math.PI * 2)
                        ctx.fill();
                    }
                }
            }




            TapHandler{
                enabled: appController.playorReplay && appController.connectionText.length === 0
                gesturePolicy: TapHandler.ReleaseWithinBounds
                onTapped: {
                    let xAndy = locateCell(eventPoint.position.x, eventPoint.position.y)
                    games.clickCell(xAndy.Row, xAndy.Col)

                    console.log("行列 : " + xAndy.Row + " , " + xAndy.Col)
                    console.log("在棋盘的相对坐标 : " + eventPoint.position.x + " , " + eventPoint.position.y)

                }
            }


            Component.onCompleted: {
                pieceContainer.updatePieces()
            }

            Connections{
                target: games
                function onPiecesChanged() {pieceContainer.updatePieces()}
                function onPossibleMovesChanged() {canvasPosId.requestPaint()}
                function onPieceSound() { console.log("pieceSound triggered, status:", soundId.pieceMoveSound.status, "playing:", soundId.pieceMoveSound.playing); soundId.pieceMoveSound.play()}
                function onCheckSound() { console.log("checkSound triggered, status:", soundId.checkSound.status, "playing:", soundId.checkSound.playing); soundId.checkSound.play()}
                function onOpenMusic() {soundId.backMusic.play()}
                function onCloseMusic() {soundId.backMusic.stop()}
            }

            Connections{
                target: mainWindow
                function onVisibilityChanged() {
                    board.updateBoarGeometry()
                    canvasPosId.requestPaint()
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
            clip: true



            ColumnLayout{
                visible: appController.playorReplay && appController.connectionText.length === 0
                anchors.fill: parent
                anchors.margins: 18
                spacing: mainWindow.width / 80

            Label{
                // 游戏模式
                text: games.modeText
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                font.pixelSize: mainWindow.width / 40
                font.bold: true
                color: "#3d2513"
            }

            Rectangle{
                Layout.fillWidth: true
                Layout.preferredHeight: 1
                color: "#c9a87c"
            }

            RowLayout{
                spacing: 10
                Label{
                    text: "当前执棋子: "
                    font.pixelSize: mainWindow.width / 50
                    color: "#3d2513"
                    Layout.alignment: Text.AlignHCenter | Text.AlignVCenter

                }
                Label{
                    text: games.turn ? "红方" : "黑方"
                    color: games.turn ? "red" : "black"
                    font.pixelSize: mainWindow.width / 46
                    font.bold: true
                    Layout.alignment: Text.AlignHCenter | Text.AlignVCenter
                }
            }
            Row{
                spacing: 10
                Label{
                    text: "我的阵营: "
                    font.pixelSize: mainWindow.width / 50
                     color: "#3d2513"
                }
                Label{
                    text: games.side ? "红方" : "黑方"
                    color: games.side ? "red" : "black"
                    font.pixelSize: mainWindow.width / 46
                }
            }
            Label{
                text: "回合: " + games.turnCount
                font.pixelSize: mainWindow.width/ 50
                color: "#3d2513"
            }

            Label{
                visible: games.opponentPlayerName.length > 0
                text: "敌方玩家:" + games.opponentPlayerName
                color: "#482d0e"
                font.pixelSize: mainWindow.width/ 50
                font.bold: true
            }

            Rectangle{
                Layout.fillWidth: true
                Layout.preferredHeight: 1
                color: "#c9a87c"
            }

            Label{
                visible: games.aiThinking
                text: "ai思考中"
                font.pixelSize: mainWindow.width / 46
                color: "#80461b"
            }

            Label{
                visible: games.checkText.length > 0
                text: games.checkText
                font.pixelSize: mainWindow.width / 46
                color: "#7a4900"
                wrapMode: Text.WordWrap
            }
            Item{
                Layout.fillHeight: true
            }

            Button{
                text: "悔棋"
                Layout.alignment: Qt.AlignHCenter
                Layout.preferredWidth: parent.width * 0.68
                Layout.preferredHeight: mainWindow.width / 40
                font.pixelSize: mainWindow.width / 62
                onClicked: appController.requestUndo()

                contentItem: Label{
                    anchors.fill: parent
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: parent.text
                    font.pixelSize: mainWindow.width / 62
                    font.bold: true
                    color: parent.enabled ? "#f5e6d0" : "#a09080"
                }

                background: Rectangle{
                    color: parent.hovered ? "#875d3a" : "#4e3723"
                    radius: mainWindow.width / 18
                    border.color: "#2c1c0d"
                    border.width: 2
                }
            }
            Button{
                text: "认输"
                Layout.alignment: Qt.AlignHCenter
                Layout.preferredWidth: parent.width * 0.68
                Layout.preferredHeight: mainWindow.width / 40
                font.pixelSize: mainWindow.width / 62
                onClicked: appController.surconfirmeRender()

                contentItem: Label{
                    anchors.fill: parent
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: parent.text
                    font.pixelSize: mainWindow.width / 62
                    font.bold: true
                    color: parent.enabled ? "#f5e6d0" : "#a09080"
                }

                background: Rectangle{
                    color: parent.hovered ? "#875d3a" : "#4e3723"
                    radius: mainWindow.width / 18
                    border.color: "#2c1c0d"
                    border.width: 2
                }
            }


            Button{
                text: "设置"
                Layout.alignment: Qt.AlignHCenter
                Layout.preferredWidth: parent.width * 0.68
                Layout.preferredHeight: mainWindow.width / 40
                onClicked: settingId.open()

                contentItem: Label{
                    anchors.fill: parent
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    text: parent.text
                    font.pixelSize: mainWindow.width / 62
                    font.bold: true
                    color: parent.enabled ? "#f5e6d0" : "#a09080"
                }

                background: Rectangle{
                    color: parent.hovered ? "#875d3a" : "#4e3723"
                    radius: mainWindow.width / 18
                    border.color: "#2c1c0d"
                    border.width: 2
                    }
                }
            }









            ColumnLayout{
                // 棋局复现面板
                visible: !appController.playorReplay
                anchors.fill: parent
                anchors.margins: 18
                spacing: mainWindow.width / 70

                Label{
                    text: "棋局复现"
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: mainWindow.width / 38
                    font.bold: true
                    color: "#3d2513"
                }

                Rectangle{
                    Layout.fillWidth: true
                    Layout.preferredHeight: 1
                    color: "#c9a87c"
                }

                Label{
                    text: games.modeText
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    horizontalAlignment: Text.AlignHCenter
                    font.pixelSize: mainWindow.width / 52
                    color: "#5a3d1a"
                }

                Item{ Layout.fillHeight: true }


                Rectangle{
                    Layout.alignment: Qt.AlignHCenter
                    Layout.preferredWidth: parent.width * 0.75
                    Layout.preferredHeight: mainWindow.width / 22
                    radius: mainWindow.width / 40
                    color: "#e8d5b7"
                    border.color: "#c9a87c"
                    border.width: 1

                    Label{
                        anchors.centerIn: parent
                        text: "第 " + appController.replayCurrentStep
                              + " / " + appController.replayStepsCount + " 步"
                        font.pixelSize: mainWindow.width / 54
                        font.bold: true
                        color: "#3d2513"
                    }
                }


                Slider{
                    id: stepSliderId
                    Layout.alignment: Qt.AlignHCenter
                    Layout.preferredWidth:  parent.width * 0.85

                    from: 0
                    to: appController.replayStepsCount
                    value: appController.replayCurrentStep

                    background: Rectangle{
                        id: backSlider
                        y: (stepSliderId.height + height) / 2

                        width: stepSliderId.availableWidth
                        height: mainWindow.width / 170
                        radius: mainWindow.width / 200
                        color: "#ffb572"

                        Rectangle{
                            width: stepSliderId.visualPosition * parent.width
                            height: parent.height
                            color: "#502600"
                            radius: mainWindow.width / 200
                        }
                    }

                    handle: Rectangle{
                        x: stepSliderId.visualPosition * (stepSliderId.width)
                        y: stepSliderId.height / 2

                        implicitHeight: mainWindow.width / 80
                        implicitWidth: mainWindow.width / 80
                        width: implicitWidth
                        height: implicitHeight
                        radius: mainWindow.width / 210
                        color: "#5f594f"
                    }

                    onMoved: {
                        appController.moveTo(Math.round(stepSliderId.value))

                    }
                }


                RowLayout{
                    Layout.fillWidth: true
                    anchors.margins: 10
                    spacing: mainWindow.width / 120

                    Item {
                        Layout.fillWidth: true
                    }

                    Button{
                        id: timerButtonid
                        property bool runTimer: false
                        text: runTimer ? "⏸" : "▶"

                        Layout.preferredWidth: mainWindow.width / 30
                        Layout.preferredHeight: mainWindow.width / 30
                        background: Rectangle{
                            radius: mainWindow.width / 30
                            color: "#e9d300"
                            border.width: 2
                        }
                        contentItem: Label{
                            text: parent.text
                            font.pixelSize: mainWindow.width / 40
                            bottomPadding: parent.runTimer ? 0 : mainWindow.width / 220
                            color: "#ffffff"
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            leftPadding: parent.runTimer ? 0 : 3   // ▶ 视觉偏左，向右微调
                        }

                        onClicked: runTimer = !runTimer


                        Timer{
                            property real speed: 1000


                            id: timerId
                            interval: speed
                            running: parent.runTimer
                            repeat: true
                            onTriggered: {
                                if(stepSliderId.value == stepSliderId.to){

                                    parent.runTimer = false
                                    return
                                }
                                appController.moveNext()
                            }
                        }
                    }

                    Label{
                        text: "播放速度"
                        font.pixelSize: mainWindow.width / 66
                        color: "#3d2513"
                    }

                    ComboBox{
                        id: comboBoxId
                        textRole: "showtime"
                        Layout.preferredWidth: mainWindow.width / 10
                        Layout.preferredHeight: mainWindow.width / 43
                        currentIndex: 0
                        model: ListModel{
                            ListElement{ showtime: "1秒"; time: 1000 }
                            ListElement{ showtime: "0.75秒"; time: 750 }
                            ListElement{ showtime: "0.5秒"; time: 500 }
                        }



                        delegate: ItemDelegate{
                            width: parent.width
                            required property var model
                            required property int index

                            background: Rectangle{

                                color: comboBoxId.currentIndex === index ? "#4e3723"
                                     : highlighted ? "#875d3a"
                                     : "#fdf5e6"
                                border.color: "#8c6239"
                                border.width: 1
                            }

                            contentItem: Label{
                                text: model.showtime
                                font.pixelSize: mainWindow.width / 66
                                color: comboBoxId.currentIndex === index ? "#f5e6d0"
                                     : highlighted ? "#f5e6d0"
                                     : "#3d2513"
                                verticalAlignment: Text.AlignVCenter
                                leftPadding: 10
                            }
                        }

                        contentItem: Label {
                            text: comboBoxId.currentText
                            font.pixelSize: mainWindow.width / 66
                            color: "#3d2513"
                            verticalAlignment: Text.AlignVCenter
                            leftPadding: 10
                        }

                        background: Rectangle {
                            color: "#fdf5e6"
                            border.color: "#8c6239"
                            border.width: 1
                        }

                        onActivated: (index) => {
                            timerId.speed = model.get(index).time
                        }
                    }

                    Item {
                        Layout.fillWidth: true
                    }
                }




                Item{ Layout.preferredHeight: mainWindow.width / 100 }


                RowLayout{
                    Layout.fillWidth: true
                    spacing: mainWindow.width / 60

                    Button{
                        id: prevBtn
                        text: "◀ 上一步"
                        Layout.fillWidth: true
                        Layout.preferredHeight: mainWindow.width / 30
                        enabled: appController.replayCurrentStep > 0
                        onClicked: {
                            appController.moveBack()
                        }
                        contentItem: Label{
                            anchors.fill: parent
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            text: parent.text
                            font.pixelSize: mainWindow.width / 60
                            font.bold: true
                            color: parent.enabled ? "#f5e6d0" : "#a09080"
                        }
                        background: Rectangle{
                            anchors.fill: parent
                            radius: mainWindow.width / 22
                            color: {
                                if(!parent.enabled) return "#c8b89a"
                                return parent.hovered ? "#875d3a" : "#4e3723"
                            }
                            border.color: "#2c1c0d"
                            border.width: 2
                        }
                    }

                    Button{
                        id: nextBtn
                        text: "下一步 ▶"
                        Layout.fillWidth: true
                        Layout.preferredHeight: mainWindow.width / 30
                        enabled: appController.replayCurrentStep < appController.replayStepsCount
                        onClicked: {
                            appController.moveNext()
                        }
                        contentItem: Label{
                            anchors.fill: parent
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            text: parent.text
                            font.pixelSize: mainWindow.width / 60
                            font.bold: true
                            color: parent.enabled ? "#f5e6d0" : "#a09080"
                        }
                        background: Rectangle{
                            anchors.fill: parent
                            radius: mainWindow.width / 22
                            color: {
                                if(!parent.enabled) return "#c8b89a"
                                return parent.hovered ? "#875d3a" : "#4e3723"
                            }
                            border.color: "#2c1c0d"
                            border.width: 2
                        }
                    }
                }

                Item{ Layout.preferredHeight: mainWindow.width / 80 }


                Button{
                    Layout.alignment: Qt.AlignHCenter
                    Layout.preferredWidth: parent.width * 0.5
                    Layout.preferredHeight: mainWindow.width / 34

                    text: "返回"
                    onClicked: {
                        appController.showMainMenu()
                        appController.showHisMenu()
                        timerButtonid.runTimer = false
                    }
                    contentItem: Label{
                        anchors.fill: parent
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        text: parent.text
                        font.pixelSize: mainWindow.width / 58
                        font.bold: true
                        color: "#ffffff"
                    }
                    background: Rectangle{
                        anchors.fill: parent
                        radius: mainWindow.width / 24
                        color: parent.hovered ? "#7c0000" : "#c0392b"
                        border.color: "#5a0000"
                        border.width: 2
                    }
                }

                Item{ Layout.preferredHeight: mainWindow.width / 100 }
            }
        }
    }


















    Rectangle{
        // 主机等待连接端口提示
        id: connectText
        anchors.fill: parent
        visible: appController.connectionText.length > 0
        enabled: visible
        color: "#f8edd4"

        Column{
            anchors.centerIn: parent
            spacing: 18


            BusyIndicator{
                anchors.horizontalCenter: parent.horizontalCenter
                width: 80
                height: width
            }

            Label{
                text: appController.connectionText
                color: "black"
                font.pixelSize: 34
                font.bold: true
                horizontalAlignment: Text.AlignHCenter
            }
            Button{
                text: "返回菜单"
                width: 120
                height: 40
                anchors.horizontalCenter: parent.horizontalCenter
                background: Rectangle{
                    color: parent.hovered ? "#a8744a" : "#8c6239"
                    radius: 10
                    border.color: "black"
                    border.width: 3
                }
                onClicked: appController.showMainMenu()
            }
        }
    }



    Rectangle{
        // 游戏结算界面
        id: overGameId
        anchors.fill: parent
        visible: games.gameOver
        color: Qt.rgba(147, 120, 100, 0.6)

        Column{
            anchors.centerIn: parent
            spacing: 20
            Label{
                id: overText
                text: games.gameOverText
                font.pixelSize: mainWindow.width / 26
                color: games.turn ? "black" : "red"
                horizontalAlignment: Text.AlignHCenter
                width: overGameId.width
            }
            Label{
                text: "点击任意处退出游戏"
                color: "black"
                font.pixelSize: mainWindow.width / 62
                horizontalAlignment: Text.AlignHCenter
                width: overGameId.width
            }
        }
        TapHandler{
            onTapped: appController.showMainMenu()
        }
    }
}
