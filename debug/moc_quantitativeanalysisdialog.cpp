/****************************************************************************
** Meta object code from reading C++ file 'quantitativeanalysisdialog.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../quantitativeanalysisdialog.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'quantitativeanalysisdialog.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ProbabilityDataEntryWidget_t {
    QByteArrayData data[17];
    char stringdata0[299];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_ProbabilityDataEntryWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_ProbabilityDataEntryWidget_t qt_meta_stringdata_ProbabilityDataEntryWidget = {
    {
QT_MOC_LITERAL(0, 0, 26), // "ProbabilityDataEntryWidget"
QT_MOC_LITERAL(1, 27, 12), // "dataModified"
QT_MOC_LITERAL(2, 40, 0), // ""
QT_MOC_LITERAL(3, 41, 23), // "onEventSelectionChanged"
QT_MOC_LITERAL(4, 65, 18), // "onInputModeChanged"
QT_MOC_LITERAL(5, 84, 5), // "index"
QT_MOC_LITERAL(6, 90, 25), // "onProbabilityValueChanged"
QT_MOC_LITERAL(7, 116, 5), // "value"
QT_MOC_LITERAL(8, 122, 20), // "onFailureRateChanged"
QT_MOC_LITERAL(9, 143, 20), // "onMissionTimeChanged"
QT_MOC_LITERAL(10, 164, 24), // "onFailureRateUnitChanged"
QT_MOC_LITERAL(11, 189, 4), // "text"
QT_MOC_LITERAL(12, 194, 24), // "onMissionTimeUnitChanged"
QT_MOC_LITERAL(13, 219, 21), // "onApplyCurrentClicked"
QT_MOC_LITERAL(14, 241, 21), // "onResetCurrentClicked"
QT_MOC_LITERAL(15, 263, 27), // "onScientificNotationToggled"
QT_MOC_LITERAL(16, 291, 7) // "checked"

    },
    "ProbabilityDataEntryWidget\0dataModified\0"
    "\0onEventSelectionChanged\0onInputModeChanged\0"
    "index\0onProbabilityValueChanged\0value\0"
    "onFailureRateChanged\0onMissionTimeChanged\0"
    "onFailureRateUnitChanged\0text\0"
    "onMissionTimeUnitChanged\0onApplyCurrentClicked\0"
    "onResetCurrentClicked\0onScientificNotationToggled\0"
    "checked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ProbabilityDataEntryWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      11,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   69,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       3,    0,   70,    2, 0x08 /* Private */,
       4,    1,   71,    2, 0x08 /* Private */,
       6,    1,   74,    2, 0x08 /* Private */,
       8,    1,   77,    2, 0x08 /* Private */,
       9,    1,   80,    2, 0x08 /* Private */,
      10,    1,   83,    2, 0x08 /* Private */,
      12,    1,   86,    2, 0x08 /* Private */,
      13,    0,   89,    2, 0x08 /* Private */,
      14,    0,   90,    2, 0x08 /* Private */,
      15,    1,   91,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    5,
    QMetaType::Void, QMetaType::Double,    7,
    QMetaType::Void, QMetaType::Double,    7,
    QMetaType::Void, QMetaType::Double,    7,
    QMetaType::Void, QMetaType::QString,   11,
    QMetaType::Void, QMetaType::QString,   11,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,   16,

       0        // eod
};

void ProbabilityDataEntryWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ProbabilityDataEntryWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->dataModified(); break;
        case 1: _t->onEventSelectionChanged(); break;
        case 2: _t->onInputModeChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->onProbabilityValueChanged((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 4: _t->onFailureRateChanged((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 5: _t->onMissionTimeChanged((*reinterpret_cast< double(*)>(_a[1]))); break;
        case 6: _t->onFailureRateUnitChanged((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 7: _t->onMissionTimeUnitChanged((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 8: _t->onApplyCurrentClicked(); break;
        case 9: _t->onResetCurrentClicked(); break;
        case 10: _t->onScientificNotationToggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ProbabilityDataEntryWidget::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&ProbabilityDataEntryWidget::dataModified)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject ProbabilityDataEntryWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_ProbabilityDataEntryWidget.data,
    qt_meta_data_ProbabilityDataEntryWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *ProbabilityDataEntryWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ProbabilityDataEntryWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ProbabilityDataEntryWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int ProbabilityDataEntryWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 11;
    }
    return _id;
}

// SIGNAL 0
void ProbabilityDataEntryWidget::dataModified()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
struct qt_meta_stringdata_QuantitativeAnalysisDialog_t {
    QByteArrayData data[9];
    char stringdata0[132];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_QuantitativeAnalysisDialog_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_QuantitativeAnalysisDialog_t qt_meta_stringdata_QuantitativeAnalysisDialog = {
    {
QT_MOC_LITERAL(0, 0, 26), // "QuantitativeAnalysisDialog"
QT_MOC_LITERAL(1, 27, 24), // "onRunQualitativeAnalysis"
QT_MOC_LITERAL(2, 52, 0), // ""
QT_MOC_LITERAL(3, 53, 25), // "onRunQuantitativeAnalysis"
QT_MOC_LITERAL(4, 79, 13), // "onExportToPdf"
QT_MOC_LITERAL(5, 93, 11), // "onReAnalyze"
QT_MOC_LITERAL(6, 105, 7), // "onClose"
QT_MOC_LITERAL(7, 113, 12), // "onTabChanged"
QT_MOC_LITERAL(8, 126, 5) // "index"

    },
    "QuantitativeAnalysisDialog\0"
    "onRunQualitativeAnalysis\0\0"
    "onRunQuantitativeAnalysis\0onExportToPdf\0"
    "onReAnalyze\0onClose\0onTabChanged\0index"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_QuantitativeAnalysisDialog[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   44,    2, 0x08 /* Private */,
       3,    0,   45,    2, 0x08 /* Private */,
       4,    0,   46,    2, 0x08 /* Private */,
       5,    0,   47,    2, 0x08 /* Private */,
       6,    0,   48,    2, 0x08 /* Private */,
       7,    1,   49,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    8,

       0        // eod
};

void QuantitativeAnalysisDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<QuantitativeAnalysisDialog *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->onRunQualitativeAnalysis(); break;
        case 1: _t->onRunQuantitativeAnalysis(); break;
        case 2: _t->onExportToPdf(); break;
        case 3: _t->onReAnalyze(); break;
        case 4: _t->onClose(); break;
        case 5: _t->onTabChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject QuantitativeAnalysisDialog::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_QuantitativeAnalysisDialog.data,
    qt_meta_data_QuantitativeAnalysisDialog,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *QuantitativeAnalysisDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *QuantitativeAnalysisDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_QuantitativeAnalysisDialog.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int QuantitativeAnalysisDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 6;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
