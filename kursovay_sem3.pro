QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    dialog_1.cpp \
    dialog_2_mode.cpp \
    dialog_3_parametr.cpp \
    kazakov.cpp \
    main.cpp

HEADERS += \
    dialog_1.h \
    dialog_2_mode.h \
    dialog_3_parametr.h \
    kazakov.h

FORMS += \
    kazakov.ui

RESOURCES += resources.qrc

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
