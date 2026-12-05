QT += widgets network
CONFIG += c++17
TEMPLATE = app
TARGET = FileManager

SOURCES += main.cpp \
           filemanager.cpp \
           storageadvisor.cpp \
           aiapiclient.cpp

HEADERS += filemanager.h \
           storageadvisor.h \
           aiapiclient.h

RESOURCES += resources.qrc
