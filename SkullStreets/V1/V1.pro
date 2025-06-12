QT       += core gui
QT += multimedia


greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    creditscreen.cpp \
    enemy.cpp \
    game.cpp \
    gameover.cpp \
    gui.cpp \
    item.cpp \
    leaderboardscreen.cpp \
    main.cpp \
    map.cpp \
    menu.cpp \
    obstacle.cpp \
    player.cpp \
    settingscreen.cpp \
    settingsmanager.cpp \
    trap.cpp \
    winscreen.cpp

HEADERS += \
    creditscreen.h \
    enemy.h \
    game.h \
    gameover.h \
    gui.h \
    item.h \
    leaderboardscreen.h \
    map.h \
    menu.h \
    obstacle.h \
    player.h \
    settingscreen.h \
    settingsmanager.h \
    trap.h \
    typeDef.h \
    winscreen.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    sources.qrc
