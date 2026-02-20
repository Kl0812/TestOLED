QT += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

RC_ICONS = image/TestOLED.ico

SOURCES += \
    about.cpp \
    cfg.cpp \
    crc.c \
    create.cpp \
    edit.cpp \
    gamma.cpp \
    global.cpp \
    gpio.cpp \
    main.cpp \
    option.cpp \
    panelbase.cpp \
    panelcmd.cpp \
    rmd_datthread.cpp \
    setupebd.cpp \
    testoled.cpp \
    usercmd.cpp

HEADERS += \
    about.h \
    cfg.h \
    crc.h \
    create.h \
    dsp.h \
    edit.h \
    gamma.h \
    global.h \
    gpio.h \
    inf.h \
    macro.h \
    nmc.h \
    option.h \
    panelbase.h \
    panelcmd.h \
    rmd_datthread.h \
    setupebd.h \
    testoled.h \
    usercmd.h

FORMS += \
    about.ui \
    create.ui \
    edit.ui \
    gpio.ui \
    option.ui \
    panelbase.ui \
    panelcmd.ui \
    setupebd.ui \
    testoled.ui \
    usercmd.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
  image/Green light.png \
  image/Green light.png \
  image/Green light.png \
  image/Red light.png \
  image/Sphere aqua.png \
  image/Sphere graphite.png \
  image/Sphere green.png \
  image/Sphere red.png \
  image/Sphere yellow.png

RESOURCES += \
  TestOLED.qrc
