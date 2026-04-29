/****************************************************************************
** Meta object code from reading C++ file 'widget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../widget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'widget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Widget_t {
    QByteArrayData data[20];
    char stringdata0[294];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Widget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Widget_t qt_meta_stringdata_Widget = {
    {
QT_MOC_LITERAL(0, 0, 6), // "Widget"
QT_MOC_LITERAL(1, 7, 12), // "onNewProject"
QT_MOC_LITERAL(2, 20, 0), // ""
QT_MOC_LITERAL(3, 21, 13), // "onOpenProject"
QT_MOC_LITERAL(4, 35, 13), // "onSaveProject"
QT_MOC_LITERAL(5, 49, 15), // "onSaveProjectAs"
QT_MOC_LITERAL(6, 65, 14), // "onCloseProject"
QT_MOC_LITERAL(7, 80, 17), // "onEditProjectInfo"
QT_MOC_LITERAL(8, 98, 6), // "onExit"
QT_MOC_LITERAL(9, 105, 21), // "onQualitativeAnalysis"
QT_MOC_LITERAL(10, 127, 16), // "onProjectCreated"
QT_MOC_LITERAL(11, 144, 15), // "onProjectOpened"
QT_MOC_LITERAL(12, 160, 14), // "onProjectSaved"
QT_MOC_LITERAL(13, 175, 15), // "onProjectClosed"
QT_MOC_LITERAL(14, 191, 20), // "onProjectInfoChanged"
QT_MOC_LITERAL(15, 212, 24), // "onProjectModifiedChanged"
QT_MOC_LITERAL(16, 237, 8), // "modified"
QT_MOC_LITERAL(17, 246, 14), // "onProjectError"
QT_MOC_LITERAL(18, 261, 12), // "errorMessage"
QT_MOC_LITERAL(19, 274, 19) // "onWorkspaceModified"

    },
    "Widget\0onNewProject\0\0onOpenProject\0"
    "onSaveProject\0onSaveProjectAs\0"
    "onCloseProject\0onEditProjectInfo\0"
    "onExit\0onQualitativeAnalysis\0"
    "onProjectCreated\0onProjectOpened\0"
    "onProjectSaved\0onProjectClosed\0"
    "onProjectInfoChanged\0onProjectModifiedChanged\0"
    "modified\0onProjectError\0errorMessage\0"
    "onWorkspaceModified"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Widget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      16,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   94,    2, 0x08 /* Private */,
       3,    0,   95,    2, 0x08 /* Private */,
       4,    0,   96,    2, 0x08 /* Private */,
       5,    0,   97,    2, 0x08 /* Private */,
       6,    0,   98,    2, 0x08 /* Private */,
       7,    0,   99,    2, 0x08 /* Private */,
       8,    0,  100,    2, 0x08 /* Private */,
       9,    0,  101,    2, 0x08 /* Private */,
      10,    0,  102,    2, 0x08 /* Private */,
      11,    0,  103,    2, 0x08 /* Private */,
      12,    0,  104,    2, 0x08 /* Private */,
      13,    0,  105,    2, 0x08 /* Private */,
      14,    0,  106,    2, 0x08 /* Private */,
      15,    1,  107,    2, 0x08 /* Private */,
      17,    1,  110,    2, 0x08 /* Private */,
      19,    0,  113,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,   16,
    QMetaType::Void, QMetaType::QString,   18,
    QMetaType::Void,

       0        // eod
};

void Widget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Widget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->onNewProject(); break;
        case 1: _t->onOpenProject(); break;
        case 2: _t->onSaveProject(); break;
        case 3: _t->onSaveProjectAs(); break;
        case 4: _t->onCloseProject(); break;
        case 5: _t->onEditProjectInfo(); break;
        case 6: _t->onExit(); break;
        case 7: _t->onQualitativeAnalysis(); break;
        case 8: _t->onProjectCreated(); break;
        case 9: _t->onProjectOpened(); break;
        case 10: _t->onProjectSaved(); break;
        case 11: _t->onProjectClosed(); break;
        case 12: _t->onProjectInfoChanged(); break;
        case 13: _t->onProjectModifiedChanged((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 14: _t->onProjectError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 15: _t->onWorkspaceModified(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject Widget::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_Widget.data,
    qt_meta_data_Widget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *Widget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Widget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Widget.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int Widget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 16)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 16;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
