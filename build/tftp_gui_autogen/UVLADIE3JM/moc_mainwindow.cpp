/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../src/mainwindow.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.4.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
namespace {
struct qt_meta_stringdata_MainWindow_t {
    uint offsetsAndSizes[38];
    char stringdata0[11];
    char stringdata1[17];
    char stringdata2[1];
    char stringdata3[19];
    char stringdata4[15];
    char stringdata5[20];
    char stringdata6[10];
    char stringdata7[4];
    char stringdata8[24];
    char stringdata9[22];
    char stringdata10[9];
    char stringdata11[21];
    char stringdata12[11];
    char stringdata13[19];
    char stringdata14[23];
    char stringdata15[6];
    char stringdata16[20];
    char stringdata17[15];
    char stringdata18[24];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_MainWindow_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_MainWindow_t qt_meta_stringdata_MainWindow = {
    {
        QT_MOC_LITERAL(0, 10),  // "MainWindow"
        QT_MOC_LITERAL(11, 16),  // "browseClientFile"
        QT_MOC_LITERAL(28, 0),  // ""
        QT_MOC_LITERAL(29, 18),  // "browseServerFolder"
        QT_MOC_LITERAL(48, 14),  // "startClientPut"
        QT_MOC_LITERAL(63, 19),  // "onSaveServerClicked"
        QT_MOC_LITERAL(83, 9),  // "appendLog"
        QT_MOC_LITERAL(93, 3),  // "msg"
        QT_MOC_LITERAL(97, 23),  // "readClientProcessOutput"
        QT_MOC_LITERAL(121, 21),  // "clientProcessFinished"
        QT_MOC_LITERAL(143, 8),  // "exitCode"
        QT_MOC_LITERAL(152, 20),  // "QProcess::ExitStatus"
        QT_MOC_LITERAL(173, 10),  // "exitStatus"
        QT_MOC_LITERAL(184, 18),  // "clientProcessError"
        QT_MOC_LITERAL(203, 22),  // "QProcess::ProcessError"
        QT_MOC_LITERAL(226, 5),  // "error"
        QT_MOC_LITERAL(232, 19),  // "refreshServerStatus"
        QT_MOC_LITERAL(252, 14),  // "toggleDarkMode"
        QT_MOC_LITERAL(267, 23)   // "readServerJournalOutput"
    },
    "MainWindow",
    "browseClientFile",
    "",
    "browseServerFolder",
    "startClientPut",
    "onSaveServerClicked",
    "appendLog",
    "msg",
    "readClientProcessOutput",
    "clientProcessFinished",
    "exitCode",
    "QProcess::ExitStatus",
    "exitStatus",
    "clientProcessError",
    "QProcess::ProcessError",
    "error",
    "refreshServerStatus",
    "toggleDarkMode",
    "readServerJournalOutput"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_MainWindow[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
      11,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   80,    2, 0x08,    1 /* Private */,
       3,    0,   81,    2, 0x08,    2 /* Private */,
       4,    0,   82,    2, 0x08,    3 /* Private */,
       5,    0,   83,    2, 0x08,    4 /* Private */,
       6,    1,   84,    2, 0x08,    5 /* Private */,
       8,    0,   87,    2, 0x08,    7 /* Private */,
       9,    2,   88,    2, 0x08,    8 /* Private */,
      13,    1,   93,    2, 0x08,   11 /* Private */,
      16,    0,   96,    2, 0x08,   13 /* Private */,
      17,    0,   97,    2, 0x08,   14 /* Private */,
      18,    0,   98,    2, 0x08,   15 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    7,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, 0x80000000 | 11,   10,   12,
    QMetaType::Void, 0x80000000 | 14,   15,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject MainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_MainWindow.offsetsAndSizes,
    qt_meta_data_MainWindow,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_MainWindow_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<MainWindow, std::true_type>,
        // method 'browseClientFile'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'browseServerFolder'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'startClientPut'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onSaveServerClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'appendLog'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'readClientProcessOutput'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'clientProcessFinished'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<QProcess::ExitStatus, std::false_type>,
        // method 'clientProcessError'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<QProcess::ProcessError, std::false_type>,
        // method 'refreshServerStatus'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'toggleDarkMode'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'readServerJournalOutput'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MainWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->browseClientFile(); break;
        case 1: _t->browseServerFolder(); break;
        case 2: _t->startClientPut(); break;
        case 3: _t->onSaveServerClicked(); break;
        case 4: _t->appendLog((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->readClientProcessOutput(); break;
        case 6: _t->clientProcessFinished((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QProcess::ExitStatus>>(_a[2]))); break;
        case 7: _t->clientProcessError((*reinterpret_cast< std::add_pointer_t<QProcess::ProcessError>>(_a[1]))); break;
        case 8: _t->refreshServerStatus(); break;
        case 9: _t->toggleDarkMode(); break;
        case 10: _t->readServerJournalOutput(); break;
        default: ;
        }
    }
}

const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 11;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
