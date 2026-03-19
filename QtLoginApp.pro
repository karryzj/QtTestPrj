QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = QtLoginApp
TEMPLATE = app

SOURCES += \
    src/main.cpp \
    src/logindialog.cpp \
    src/mainwindow.cpp

HEADERS += \
    src/logindialog.h \
    src/mainwindow.h

RESOURCES += \
    resources/resources.qrc

DISTFILES += \
    resources/style.qss
