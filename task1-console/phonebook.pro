TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
TARGET = phonebook

SOURCES += \
    main.cpp \
    Contact.cpp \
    Validator.cpp \
    FileStorage.cpp

HEADERS += \
    Contact.h \
    Validator.h \
    FileStorage.h