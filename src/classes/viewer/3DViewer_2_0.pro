QT       += core gui opengl

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
greaterThan(QT_MAJOR_VERSION, 5): QT += openglwidgets


CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    MainWindow.cpp \
    openglwidget.cpp \
    main.cpp \
    ../factory.cpp \
    ../figure.cpp \
    ../transformMatrix.cpp \
    ../../matrix/s21_matrix.cpp \

HEADERS += \
    MainWindow.h \
    openglwidget.h \
    ../controller.h \
    ../facade.h \
    ../scene.h \
    ../centerCoordinates.h \
    ../factory.h \
    ../figure.h \
    ../baseFileReader.h \
    ../fileReader.h \
    ../transformMatrix.h \
    ../printRule.h \
    ../../matrix/matrix.h \
    ../../matrix/vector.h \
    ../../matrix/s21_matrix.h

FORMS += \
    MainWindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

include(../../QtGifImage/src/gifimage/qtgifimage.pri)
