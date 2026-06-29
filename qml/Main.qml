import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Chinese_Chess_Game 1.0

ApplicationWindow {
    id: mainWindow
    width: 1120
    height: 760
    visible: true
    title: qsTr("中国象棋")


    AppController{
        //AppController引入的实例
        id: appController
    }

    property var games: appController.game()

    Sound{
        id: soundId
    }





    StackLayout{
        id: stackLayoutId
        anchors.fill: parent
        currentIndex: appController.pageIndex



        MainMenuPage{
            // 主菜单页面
            id: mainMenuPage
        }

        NetPage{
            // 网络页面
            id: netPage

        }

        GamePage{
            // 游戏页面
            id: gamePage
        }

        HistoryPage{
            // 战绩界面
            id: historyPage
        }

    }

    Setting{
        id: settingId
        anchors.centerIn: parent
        modal: true
        closePolicy: Popup.NoAutoClose
        width: mainWindow.width / 4
        height: mainWindow.width * 0.2
    }

    DialogHint{
        // 弹窗/消息框
        id: hintId
    }
}
