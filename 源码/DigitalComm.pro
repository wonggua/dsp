QT += core gui widgets concurrent
CONFIG += c++17 release
CONFIG -= debug_and_release
TEMPLATE = app
TARGET = DigitalComm
win32: RC_FILE = DigitalComm.rc
win32-msvc*: QMAKE_CXXFLAGS += /utf-8
SOURCES += main.cpp Dsp.cpp Plot.cpp Experiments.cpp Glass.cpp
HEADERS += Dsp.h Plot.h Experiments.h TraceDelegate.h Glass.h MonoFields.h
FORMS += MainWindow.ui

# Keep private fonts and their licenses alongside out-of-source builds.
!equals(PWD, $$OUT_PWD) {
    appFonts.files = $$files($$PWD/fonts/*)
    appFonts.path = fonts
    COPIES += appFonts
}

