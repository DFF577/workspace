
QT       += core xml network
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

TEMPLATE = lib
TARGET = com_protocol_dqyclzycs_1_0_0
DEFINES += dqyclzycslib

include(../../../../include/global.prf)
include($$INCLUDE_DIR/ctkPluginFramework.prf)
include($$INCLUDE_DIR/eventadmin.prf)
include($$INCLUDE_DIR/metadata.prf)
include($$INCLUDE_DIR/systemmonitortopic.prf)
include($$INCLUDE_DIR/logmanager.prf)

CONFIG(release, debug|release) {
  message( $${TARGET}" Configuring for release build..." )
  DESTDIR = $$PWD/../../../../release/plugins/rxplugins/$${TARGET}
  INCLUDEPATH += ./GeneratedFiles/Release\
 ./../../../../include/components/xmlloader \
 ./../../../../include/components/xmlloader/data
  LIBS += -L"$$PWD/../../../../libs/fw" \
    -lCTKCore \
    -lCTKPluginFramework

} else:CONFIG(debug, debug|release) {
  message( $${TARGET}" Configuring for debug build..." )
  DESTDIR = $$PWD/../../../../debug/plugins/rxplugins/$${TARGET}
  INCLUDEPATH += ./GeneratedFiles/Debug\
 ./../../../../include/components/xmlloader \
 ./../../../../include/components/xmlloader/data
  LIBS += -L"$$PWD/../../../../libs/fw" \
    -lCTKCored \
    -lCTKPluginFrameworkd

}


INCLUDEPATH += ./GeneratedFiles \
    . \
    ./../../../../include/fw/Libs/PluginFramework \
    ./../../../../include/fw/Libs/Core \


SOURCES += \
    dqyclzycsactivator.cpp \
    dqyclzycshandler.cpp \
    dqyclzycs.cpp

HEADERS  +=\
    dqyclzycsactivator.h \
    dqyclzycshandler.h \
    dqyclzycs.h



deployment.files = $$PWD/deployment/* \
                    $$PWD/MANIFEST.MF

deployment.path = $$DESTDIR/


INSTALLS += deployment

DISTFILES += \
    com.protocol.dqyclzycs

RESOURCES += \ 
    com.protocol.dqyclzycs.qrc

