QT += core

CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += \
    main.cpp \
    rle.cpp \
    lz78.cpp \
    rotacion.cpp \
    xor_simple.cpp

HEADERS += \
    rle.h \
    lz78.h \
    rotacion.h \
    xor_simple.h