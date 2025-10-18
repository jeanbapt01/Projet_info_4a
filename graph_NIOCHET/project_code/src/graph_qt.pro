QT += core widgets gui

TARGET = graph_qt
TEMPLATE = app

CONFIG += c++17

SOURCES += \
    main_qt.cpp \
    graph.cpp \
    vertex.cpp \
    edge.cpp \
    mapviewer.cpp \
    mainwindow.cpp

HEADERS += \
    graph.h \
    vertex.h \
    edge.h \
    commify.h \
    mapviewer.h \
    mainwindow.h

INCLUDEPATH += .