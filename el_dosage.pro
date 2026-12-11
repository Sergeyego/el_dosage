QT += widgets network xml

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    dialognew/dialognew.cpp \
    formbackfill/formbackfill.cpp \
    formbackfillhist/formbackfillhist.cpp \
    formcomp/formcomp.cpp \
    formdoz/formdoz.cpp \
    formpartcomp/formpartcomp.cpp \
    formrcp/formrcp.cpp \
    formrepdoz/formrepdoz.cpp \
    formreport/formreport.cpp \
    formreppack/formreppack.cpp \
    main.cpp \
    mainwindow.cpp \
    models/modelrcpconf.cpp \
    progressreportdialog/progressreportdialog.cpp \
    rest/relmodels.cpp \
    rest/restcombobox.cpp \
    rest/restconnection.cpp \
    rest/restdateedit.cpp \
    rest/resterror.cpp \
    rest/restfilter.cpp \
    rest/restitemdelegate.cpp \
    rest/restlogin.cpp \
    rest/restmapper.cpp \
    rest/restrelmodel.cpp \
    rest/restrotablemodel.cpp \
    rest/resttabledialog.cpp \
    rest/resttablemodel.cpp \
    rest/resttableview.cpp \
    rest/tempfilemanager.cpp \
    rest_olap/axiswidget.cpp \
    rest_olap/cubewidget.cpp \
    rest_olap/cubic.cpp \
    rest_olap/dialogolapflt.cpp \
    rest_olap/formfilter.cpp \
    rest_olap/olapmodel.cpp \
    tabmanager.cpp \
    widgets/doublelineedit.cpp \
    widgets/formedtresttbl.cpp

HEADERS += \
    dialognew/dialognew.h \
    formbackfill/formbackfill.h \
    formbackfillhist/formbackfillhist.h \
    formcomp/formcomp.h \
    formdoz/formdoz.h \
    formpartcomp/formpartcomp.h \
    formrcp/formrcp.h \
    formrepdoz/formrepdoz.h \
    formreport/formreport.h \
    formreppack/formreppack.h \
    mainwindow.h \
    models/modelrcpconf.h \
    progressreportdialog/progressreportdialog.h \
    rest/relmodels.h \
    rest/restcombobox.h \
    rest/restconnection.h \
    rest/restdateedit.h \
    rest/resterror.h \
    rest/restfilter.h \
    rest/restitemdelegate.h \
    rest/restlogin.h \
    rest/restmapper.h \
    rest/restrelmodel.h \
    rest/restrotablemodel.h \
    rest/resttabledialog.h \
    rest/resttablemodel.h \
    rest/resttableview.h \
    rest/resttypes.h \
    rest/tempfilemanager.h \
    rest_olap/axiswidget.h \
    rest_olap/cubewidget.h \
    rest_olap/cubic.h \
    rest_olap/dialogolapflt.h \
    rest_olap/formfilter.h \
    rest_olap/olapmodel.h \
    tabmanager.h \
    widgets/doublelineedit.h \
    widgets/formedtresttbl.h

FORMS += \
    dialognew/dialognew.ui \
    formbackfill/formbackfill.ui \
    formbackfillhist/formbackfillhist.ui \
    formcomp/formcomp.ui \
    formdoz/formdoz.ui \
    formpartcomp/formpartcomp.ui \
    formrcp/formrcp.ui \
    formrepdoz/formrepdoz.ui \
    formreport/formreport.ui \
    formreppack/formreppack.ui \
    mainwindow.ui \
    progressreportdialog/progressreportdialog.ui \
    rest/restlogin.ui \
    rest/resttabledialog.ui \
    rest_olap/axiswidget.ui \
    rest_olap/cubewidget.ui \
    rest_olap/dialogolapflt.ui \
    rest_olap/formfilter.ui \
    widgets/formedtresttbl.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

win32:RC_FILE = ico.rc
macx:ICON = ico.icns

RESOURCES += \
    res.qrc

DISTFILES += \
    ico.rc
