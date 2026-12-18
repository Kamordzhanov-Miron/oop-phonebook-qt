QT       += core gui sql
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
CONFIG += c++17
TARGET = phonebook-qt
TEMPLATE = app
CONFIG -= uic

SOURCES += \
    main.cpp \
    MainWindow.cpp \
    Contact.cpp \
    Validator.cpp \
    FileStorage.cpp \
    DbStorage.cpp

HEADERS += \
    MainWindow.h \
    Contact.h \
    Validator.h \
    FileStorage.h \
    DbStorage.h