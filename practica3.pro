TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        lz78.cpp \
        main.cpp \
        rle.cpp \
        rotacionbits.cpp

HEADERS += \
    lz78.h \
    rle.h \
    rotacionbits.h
