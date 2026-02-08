QT -= gui
QT += core

CONFIG += console c++17
CONFIG -= app_bundle

TARGET = asterix_example

INCLUDEPATH += ../lib/include

LIBS += -L../lib -lasterixhandler

HEADERS += \
    AsterixHandlers.h

SOURCES += \
    main.cpp
