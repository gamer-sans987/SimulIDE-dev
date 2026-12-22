# Android port. "qmake CONFIG+=android_sim" compiles the same code on a desktop for testing.
DEFINES += SIMULIDE_ANDROID

# Qt 5 has no serial port support on Android: use a do-nothing stand-in
QT -= serialport
INCLUDEPATH += $$PWD/stubs
HEADERS += $$PWD/stubs/QSerialPort $$PWD/mobile.h
SOURCES += $$PWD/mobile.cpp
INCLUDEPATH += $$PWD

# The AngelScript JIT emits x86 code only
ROOT = $$clean_path( $$PWD/.. )
SOURCES -= $$files( $$ROOT/src/angel/JIT/*.cpp, true )
HEADERS -= $$files( $$ROOT/src/angel/JIT/*.h, true )

equals( ANDROID_TARGET_ARCH, arm64-v8a ): SOURCES += $$PWD/../src/angel/src/as_callfunc_arm64_gcc.S

android {
    assets.files = $$PWD/../resources/data
    assets.path  = /assets
    INSTALLS += assets
    ANDROID_MIN_SDK_VERSION = 23
    ANDROID_TARGET_SDK_VERSION = 30
}
