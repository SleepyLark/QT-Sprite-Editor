QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    animationpreview.cpp \
    canvas.cpp \
    colorpicker.cpp \
    dialog.cpp \
    drawingtoolbar.cpp \
    frame.cpp \
    framepanel.cpp \
    main.cpp \
    mainwindow.cpp \
    menutoolbar.cpp \
    sprite.cpp

HEADERS += \
    animationpreview.h \
    canvas.h \
    colorpicker.h \
    dialog.h \
    drawingtoolbar.h \
    frame.h \
    framepanel.h \
    json.h \
    mainwindow.h \
    menutoolbar.h \
    sprite.h

FORMS += \
    dialog.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
