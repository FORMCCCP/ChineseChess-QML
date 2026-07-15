cmake_minimum_required(VERSION 4.1)
set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "d0edc3af-4c50-42ea-a356-e2862fe7a444")
# cmake_minimum_required(VERSION 4.3.2)
# set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "451f2fe2-a8a2-47c3-bc32-94786d8fc91b")
set(CMAKE_CXX_MODULE_STD ON)

project(Chinese_Chess_Game VERSION 0.1 LANGUAGES CXX)
set(QT_QML_GENERATE_QMLLS_INI ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network QuickControls2 Qml Multimedia)
qt_standard_project_setup(REQUIRES 6.11)

qt_add_executable(appChinese_Chess_Game  WIN32)
target_sources(appChinese_Chess_Game PRIVATE image.qrc)
qt_add_qml_module(appChinese_Chess_Game
    URI Chinese_Chess_Game
    VERSION 1.0
    SOURCES     main.cpp

    QML_FILES       qml/Main.qml
                    qml/MainMenuPage.qml
                    qml/GamePage.qml
                    qml/NetPage.qml
                    qml/DialogHint.qml
                    qml/PieceAnimation.qml
                    qml/Sound.qml
                    qml/Setting.qml
                    qml/HistoryPage.qml
    SOURCES appcontroller.h appcontroller.cpp
    SOURCES chessgame.h chessgame.cpp
    SOURCES enginemanger.h enginemanger.cpp
    SOURCES nettcp.h nettcp.cpp
    SOURCES roomdiscovery.h roomdiscovery.cpp
    SOURCES roommodel.h roommodel.cpp
    SOURCES Step.h
    SOURCES enumTypes.h
    QML_FILES
    SOURCES historymanager.h historymanager.cpp
)
target_compile_features(appChinese_Chess_Game PRIVATE cxx_std_23)
target_link_libraries(appChinese_Chess_Game
    PRIVATE Qt6::Quick
            Qt6::QuickControls2
            Qt6::Network
            Qt6::Qml
            Qt6::Multimedia
)

# 把引擎复制到输出目录中
add_custom_command(TARGET appChinese_Chess_Game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/engine"
    "$<TARGET_FILE_DIR:appChinese_Chess_Game>/engine"
)

set(CMAKE_INSTALL_PREFIX "/opt/${PROJECT_NAME}" CACHE PATH "Install path prefix" FORCE)

install(TARGETS appChinese_Chess_Game
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION .
)

# 安装引擎文件
install(DIRECTORY "${CMAKE_SOURCE_DIR}/engine/"
    DESTINATION "${CMAKE_INSTALL_PREFIX}/engine"
    USE_SOURCE_PERMISSIONS
)

# 安装桌面文件 (应用菜单入口)
install(FILES "${CMAKE_SOURCE_DIR}/deploy/Chinese-Chess-Game.desktop"
    DESTINATION "/usr/share/applications"
)

# 安装图标到标准路径
install(FILES "${CMAKE_SOURCE_DIR}/images/icon.png"
    DESTINATION "/usr/share/icons/hicolor/256x256/apps"
    RENAME "Chinese-Chess-Game.png"
)
# 同时安装小尺寸图标
install(FILES "${CMAKE_SOURCE_DIR}/images/icon.png"
    DESTINATION "/usr/share/icons/hicolor/128x128/apps"
    RENAME "Chinese-Chess-Game.png"
)
install(FILES "${CMAKE_SOURCE_DIR}/images/icon.png"
    DESTINATION "/usr/share/icons/hicolor/64x64/apps"
    RENAME "Chinese-Chess-Game.png"
)
install(FILES "${CMAKE_SOURCE_DIR}/images/icon.png"
    DESTINATION "/usr/share/icons/hicolor/48x48/apps"
    RENAME "Chinese-Chess-Game.png"
)
install(FILES "${CMAKE_SOURCE_DIR}/images/icon.png"
    DESTINATION "/usr/share/icons/hicolor/32x32/apps"
    RENAME "Chinese-Chess-Game.png"
)

set_target_properties(appChinese_Chess_Game PROPERTIES
    AUTORCC TRUE
)


