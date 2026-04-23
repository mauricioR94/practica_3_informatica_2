TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        archivos.cpp \
        encriptacion.cpp \
        integracion.cpp \
        lz78.cpp \
        main.cpp \
        rle.cpp \
        rotacionbits.cpp \
        xor.cpp

HEADERS += \
    archivos.h \
    encriptacion.h \
    integracion.h \
    lz78.h \
    rle.h \
    rotacionbits.h \
    xor.h
