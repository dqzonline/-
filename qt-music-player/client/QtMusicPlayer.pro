#-------------------------------------------------
#
# Qt Music Player Project
# A cross-platform music player with Qt 5
#
#-------------------------------------------------

QT       += core gui widgets network multimedia sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = QtMusicPlayer
TEMPLATE = app

# C++11 standard
CONFIG += c++11

# Output directories
DESTDIR = $$PWD/bin
OBJECTS_DIR = $$PWD/build/obj
MOC_DIR = $$PWD/build/moc
RCC_DIR = $$PWD/build/rcc
UI_DIR = $$PWD/build/ui

# Include paths
INCLUDEPATH += $$PWD/include

# Source files
SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/loginwindow.cpp \
    src/registerwindow.cpp \
    src/musiclibrary.cpp \
    src/playlistmanager.cpp \
    src/audioplayer.cpp \
    src/lrcparser.cpp \
    src/lyricswidget.cpp \
    src/networkmanager.cpp \
    src/settingsmanager.cpp \
    src/songitem.cpp \
    src/systemtray.cpp \
    src/addsongdialog.cpp \
    src/addlyricsdialog.cpp \
    src/playlistdialog.cpp

# Header files
HEADERS += \
    include/mainwindow.h \
    include/loginwindow.h \
    include/registerwindow.h \
    include/musiclibrary.h \
    include/playlistmanager.h \
    include/audioplayer.h \
    include/lrcparser.h \
    include/lyricswidget.h \
    include/networkmanager.h \
    include/settingsmanager.h \
    include/songitem.h \
    include/systemtray.h \
    include/addsongdialog.h \
    include/addlyricsdialog.h \
    include/playlistdialog.h

# Form files
FORMS += \
    forms/mainwindow.ui \
    forms/loginwindow.ui \
    forms/registerwindow.ui \
    forms/addsongdialog.ui \
    forms/addlyricsdialog.ui \
    forms/playlistdialog.ui

# Resource files
RESOURCES += \
    resources/resources.qrc

# Platform-specific settings
unix:!macx {
    # Linux
    LIBS += -lasound
}

macx {
    # macOS
    ICON = resources/icons/app.icns
}

win32 {
    # Windows
    RC_ICONS = resources/icons/app.ico
}

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
