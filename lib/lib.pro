QT -= gui
QT += core

TEMPLATE = lib
CONFIG += staticlib c++17
TARGET = asterixhandler

INCLUDEPATH += include

HEADERS += \
    include/asterixhandler/core/IAsterixConverter.h \
    include/asterixhandler/core/ThreadSafeQueue.h \
    include/asterixhandler/core/BaseAsterixDataHandler.h \
    include/asterixhandler/core/GenericAsterixUnpacker.h \
    include/asterixhandler/core/GenericDataHandler.h \
    include/asterixhandler/categories/AsterixCatBase.h \
    include/asterixhandler/categories/AsterixCat002.h \
    include/asterixhandler/categories/AsterixCat008.h \
    include/asterixhandler/categories/AsterixCat010.h \
    include/asterixhandler/categories/AsterixCat021.h \
    include/asterixhandler/categories/AsterixCat048.h \
    include/asterixhandler/categories/AsterixCat062.h \
    include/asterixhandler/datatypes/SignalProcessing.h \
    include/asterixhandler/datatypes/FlightData.h \
    include/asterixhandler/datatypes/RadarData.h \
    include/asterixhandler/datatypes/TrackData.h \
    include/asterixhandler/converters/SignalProcessingCat2Converter.h \
    include/asterixhandler/converters/SignalProcessingCat8Converter.h \
    include/asterixhandler/converters/SignalProcessingCat10Converter.h \
    include/asterixhandler/converters/FlightDataCat21Converter.h \
    include/asterixhandler/converters/RadarDataCat48Converter.h \
    include/asterixhandler/converters/TrackDataCat62Converter.h

SOURCES += \
    include/asterixhandler/core/BaseAsterixDataHandler.cpp \
    include/asterixhandler/categories/AsterixCatBase.cpp \
    include/asterixhandler/categories/AsterixCat002.cpp \
    include/asterixhandler/categories/AsterixCat008.cpp \
    include/asterixhandler/categories/AsterixCat010.cpp \
    include/asterixhandler/categories/AsterixCat021.cpp \
    include/asterixhandler/categories/AsterixCat048.cpp \
    include/asterixhandler/categories/AsterixCat062.cpp \
    include/asterixhandler/datatypes/SignalProcessing.cpp \
    include/asterixhandler/datatypes/FlightData.cpp \
    include/asterixhandler/datatypes/RadarData.cpp \
    include/asterixhandler/datatypes/TrackData.cpp \
    include/asterixhandler/converters/SignalProcessingCat2Converter.cpp \
    include/asterixhandler/converters/SignalProcessingCat8Converter.cpp \
    include/asterixhandler/converters/SignalProcessingCat10Converter.cpp \
    include/asterixhandler/converters/FlightDataCat21Converter.cpp \
    include/asterixhandler/converters/RadarDataCat48Converter.cpp \
    include/asterixhandler/converters/TrackDataCat62Converter.cpp
