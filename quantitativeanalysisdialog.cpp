#include "quantitativeanalysisdialog.h"
#include <QListWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QHeaderView>
#include <QPrinter>
#include <QPainter>
#include <QPageLayout>
#include <QFont>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QMarginsF>
#include <QGroupBox>
#include <QFormLayout>
#include <QSplitter>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSpinBox>
#include <QDebug>
#include <cmath>

ProbabilityDataEntryWidget::ProbabilityDataEntryWidget(QWidget *parent)
    : QWidget(parent)
    , m_project(nullptr)
    , m_currentEventId("")
    , m_isLoading(false)
    , m_useScientificNotation(false)
{
    createUi();
}

ProbabilityDataEntryWidget::~ProbabilityDataEntryWidget()
{
}

void ProbabilityDataEntryWidget::setProject(const QSharedPointer<Project> &project)
{
    m_project = project;
    refreshEventList();
}

void ProbabilityDataEntryWidget::setQualitativeResult(const QualitativeAnalysisResult &result)
{
    m_qualitativeResult = result;
    refreshEventList();
}

void ProbabilityDataEntryWidget::refreshEventList()
{
    if (!m_eventListWidget) return;
    
    m_eventListWidget->clear();
    m_currentEventId.clear();
    
    if (!m_project) return;
    
    QSet<QString> eventsInCutSets;
    if (!m_qualitativeResult.minimalCutSets.isEmpty()) {
        for (const MinimalCutSet &cutSet : m_qualitativeResult.minimalCutSets) {
            for (const QString &eventId : cutSet.basicEventIds) {
                eventsInCutSets.insert(eventId);
            }
        }
    }
    
    QMap<QString, QSharedPointer<Event>> allEvents = m_project->events();
    QMapIterator<QString, QSharedPointer<Event>> it(allEvents);
    
    while (it.hasNext()) {
        it.next();
        QSharedPointer<Event> event = it.value();
        
        if (event->type() == EventType::BasicEvent || 
            event->type() == EventType::UndevelopedEvent) {
            
            QString displayText = QString("%1").arg(event->name());
            
            double effectiveProb = event->calculateEffectiveProbability();
            if (QuantitativeAnalysis::isValidProbability(effectiveProb)) {
                displayText += QString(" [P=%1]").arg(formatScientificNumber(effectiveProb, 4));
            } else {
                displayText += " [未设置概率]";
            }
            
            QListWidgetItem *item = new QListWidgetItem(displayText, m_eventListWidget);
            item->setData(Qt::UserRole, event->id());
            
            if (!QuantitativeAnalysis::isValidProbability(effectiveProb)) {
                item->setForeground(QBrush(QColor(180, 80, 80)));
            }
        }
    }
    
    if (m_eventListWidget->count() > 0) {
        m_eventListWidget->setCurrentRow(0);
    }
}

void ProbabilityDataEntryWidget::saveAllChanges()
{
    if (!m_project) return;
    
    for (int i = 0; i < m_eventListWidget->count(); ++i) {
        QListWidgetItem *item = m_eventListWidget->item(i);
        QString eventId = item->data(Qt::UserRole).toString();
        QSharedPointer<Event> event = m_project->event(eventId);
        if (event) {
            saveUiToEvent(eventId);
        }
    }
    
    emit dataModified();
}

void ProbabilityDataEntryWidget::createUi()
{
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    
    QSplitter *splitter = new QSplitter(Qt::Horizontal);
    
    QWidget *listPanel = new QWidget();
    QVBoxLayout *listLayout = new QVBoxLayout(listPanel);
    listLayout->setContentsMargins(0, 0, 0, 0);
    
    QLabel *listLabel = new QLabel(tr("底事件列表"));
    listLabel->setStyleSheet("font-weight: bold; font-size: 12px;");
    listLayout->addWidget(listLabel);
    
    m_eventListWidget = new QListWidget();
    m_eventListWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    connect(m_eventListWidget, &QListWidget::currentRowChanged,
            this, &ProbabilityDataEntryWidget::onEventSelectionChanged);
    listLayout->addWidget(m_eventListWidget, 1);
    
    splitter->addWidget(listPanel);
    
    m_editorGroupBox = new QGroupBox(tr("概率数据录入"));
    QVBoxLayout *editorLayout = new QVBoxLayout(m_editorGroupBox);
    editorLayout->setSpacing(10);
    
    QHBoxLayout *modeLayout = new QHBoxLayout();
    QLabel *modeLabel = new QLabel(tr("输入方式:"));
    m_inputModeCombo = new QComboBox();
    m_inputModeCombo->addItem(tr("直接输入概率值"), static_cast<int>(Event::ProbabilityInputMode::DirectProbability));
    m_inputModeCombo->addItem(tr("失效率 + 任务时间"), static_cast<int>(Event::ProbabilityInputMode::FailureRateWithTime));
    connect(m_inputModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ProbabilityDataEntryWidget::onInputModeChanged);
    modeLayout->addWidget(modeLabel);
    modeLayout->addWidget(m_inputModeCombo);
    modeLayout->addStretch();
    editorLayout->addLayout(modeLayout);
    
    m_directProbabilityWidget = new QWidget();
    QFormLayout *probLayout = new QFormLayout(m_directProbabilityWidget);
    probLayout->setContentsMargins(0, 0, 0, 0);
    probLayout->setSpacing(8);
    
    QHBoxLayout *probInputLayout = new QHBoxLayout();
    
    m_probabilitySpin = new QDoubleSpinBox();
    m_probabilitySpin->setRange(0.0, 1.0);
    m_probabilitySpin->setDecimals(10);
    m_probabilitySpin->setSingleStep(0.0001);
    m_probabilitySpin->setToolTip(tr("概率值，必须在 (0, 1) 之间"));
    connect(m_probabilitySpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &ProbabilityDataEntryWidget::onProbabilityValueChanged);
    
    m_probabilityLineEdit = new QLineEdit();
    m_probabilityLineEdit->setPlaceholderText(tr("科学计数法: 1e-6"));
    m_probabilityLineEdit->setVisible(false);
    m_probabilityLineEdit->setToolTip(tr("支持科学计数法，如: 1.5e-6, 3e-10"));
    
    m_scientificToggleButton = new QPushButton(tr("科学计数法"));
    m_scientificToggleButton->setCheckable(true);
    connect(m_scientificToggleButton, &QPushButton::toggled,
            this, &ProbabilityDataEntryWidget::onScientificNotationToggled);
    
    probInputLayout->addWidget(m_probabilitySpin, 1);
    probInputLayout->addWidget(m_probabilityLineEdit, 1);
    probInputLayout->addWidget(m_scientificToggleButton);
    
    probLayout->addRow(tr("概率值:"), probInputLayout);
    probLayout->addRow(tr("说明:"), new QLabel(tr("有效范围: 0 < P < 1，默认0表示未设置")));
    
    editorLayout->addWidget(m_directProbabilityWidget);
    
    m_failureRateWidget = new QWidget();
    QFormLayout *frLayout = new QFormLayout(m_failureRateWidget);
    frLayout->setContentsMargins(0, 0, 0, 0);
    frLayout->setSpacing(8);
    
    QHBoxLayout *frInputLayout = new QHBoxLayout();
    m_failureRateSpin = new QDoubleSpinBox();
    m_failureRateSpin->setRange(0.0, 1.0);
    m_failureRateSpin->setDecimals(10);
    m_failureRateSpin->setSingleStep(0.000001);
    m_failureRateSpin->setToolTip(tr("失效率 λ"));
    connect(m_failureRateSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &ProbabilityDataEntryWidget::onFailureRateChanged);
    
    m_failureRateLineEdit = new QLineEdit();
    m_failureRateLineEdit->setPlaceholderText(tr("科学计数法: 1e-6"));
    m_failureRateLineEdit->setVisible(false);
    
    m_failureRateUnitCombo = new QComboBox();
    m_failureRateUnitCombo->addItem(tr("1/hour"), "1/hour");
    m_failureRateUnitCombo->addItem(tr("1/day"), "1/day");
    m_failureRateUnitCombo->addItem(tr("1/year"), "1/year");
    m_failureRateUnitCombo->addItem(tr("1/mission"), "1/mission");
    connect(m_failureRateUnitCombo, &QComboBox::currentTextChanged,
            this, &ProbabilityDataEntryWidget::onFailureRateUnitChanged);
    
    frInputLayout->addWidget(m_failureRateSpin, 1);
    frInputLayout->addWidget(m_failureRateLineEdit, 1);
    frInputLayout->addWidget(m_failureRateUnitCombo);
    
    frLayout->addRow(tr("失效率 (λ):"), frInputLayout);
    
    QHBoxLayout *mtInputLayout = new QHBoxLayout();
    m_missionTimeSpin = new QDoubleSpinBox();
    m_missionTimeSpin->setRange(0.0, 1000000.0);
    m_missionTimeSpin->setDecimals(2);
    m_missionTimeSpin->setSingleStep(1.0);
    m_missionTimeSpin->setToolTip(tr("任务时间 t"));
    connect(m_missionTimeSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &ProbabilityDataEntryWidget::onMissionTimeChanged);
    
    m_missionTimeLineEdit = new QLineEdit();
    m_missionTimeLineEdit->setPlaceholderText(tr("科学计数法"));
    m_missionTimeLineEdit->setVisible(false);
    
    m_missionTimeUnitCombo = new QComboBox();
    m_missionTimeUnitCombo->addItem(tr("hour"), "hour");
    m_missionTimeUnitCombo->addItem(tr("day"), "day");
    m_missionTimeUnitCombo->addItem(tr("year"), "year");
    m_missionTimeUnitCombo->addItem(tr("mission"), "mission");
    connect(m_missionTimeUnitCombo, &QComboBox::currentTextChanged,
            this, &ProbabilityDataEntryWidget::onMissionTimeUnitChanged);
    
    mtInputLayout->addWidget(m_missionTimeSpin, 1);
    mtInputLayout->addWidget(m_missionTimeLineEdit, 1);
    mtInputLayout->addWidget(m_missionTimeUnitCombo);
    
    frLayout->addRow(tr("任务时间 (t):"), mtInputLayout);
    
    m_calculatedProbabilityLabel = new QLabel();
    m_calculatedProbabilityLabel->setStyleSheet("font-weight: bold; color: darkblue;");
    frLayout->addRow(tr("计算概率 P=1-e^(-λt):"), m_calculatedProbabilityLabel);
    
    QLabel *formulaLabel = new QLabel(tr("公式: P = 1 - e^(-λ × t)"));
    formulaLabel->setStyleSheet("color: gray; font-size: 11px;");
    frLayout->addRow(tr(""), formulaLabel);
    
    editorLayout->addWidget(m_failureRateWidget);
    
    m_effectiveProbabilityLabel = new QLabel();
    m_effectiveProbabilityLabel->setStyleSheet("font-size: 12px; font-weight: bold;");
    editorLayout->addWidget(m_effectiveProbabilityLabel);
    
    editorLayout->addStretch();
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_applyCurrentButton = new QPushButton(tr("应用"));
    m_applyCurrentButton->setToolTip(tr("应用当前事件的修改"));
    connect(m_applyCurrentButton, &QPushButton::clicked,
            this, &ProbabilityDataEntryWidget::onApplyCurrentClicked);
    
    m_resetCurrentButton = new QPushButton(tr("重置"));
    m_resetCurrentButton->setToolTip(tr("重置为原始值"));
    connect(m_resetCurrentButton, &QPushButton::clicked,
            this, &ProbabilityDataEntryWidget::onResetCurrentClicked);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_applyCurrentButton);
    buttonLayout->addWidget(m_resetCurrentButton);
    editorLayout->addLayout(buttonLayout);
    
    splitter->addWidget(m_editorGroupBox);
    splitter->setSizes(QList<int>() << 250 << 450);
    
    mainLayout->addWidget(splitter);
    
    setLayout(mainLayout);
}

void ProbabilityDataEntryWidget::onEventSelectionChanged()
{
    QListWidgetItem *currentItem = m_eventListWidget->currentItem();
    if (!currentItem) {
        m_currentEventId.clear();
        return;
    }
    
    QString eventId = currentItem->data(Qt::UserRole).toString();
    if (eventId.isEmpty()) return;
    
    m_currentEventId = eventId;
    loadEventToUi(eventId);
}

void ProbabilityDataEntryWidget::onInputModeChanged(int index)
{
    if (m_isLoading) return;
    
    int modeData = m_inputModeCombo->itemData(index).toInt();
    Event::ProbabilityInputMode mode = static_cast<Event::ProbabilityInputMode>(modeData);
    
    if (mode == Event::ProbabilityInputMode::DirectProbability) {
        m_directProbabilityWidget->setVisible(true);
        m_failureRateWidget->setVisible(false);
    } else {
        m_directProbabilityWidget->setVisible(false);
        m_failureRateWidget->setVisible(true);
    }
    
    updateCalculatedProbability();
}

void ProbabilityDataEntryWidget::onProbabilityValueChanged(double value)
{
    Q_UNUSED(value)
    if (m_isLoading) return;
    updateCalculatedProbability();
}

void ProbabilityDataEntryWidget::onFailureRateChanged(double value)
{
    Q_UNUSED(value)
    if (m_isLoading) return;
    updateCalculatedProbability();
}

void ProbabilityDataEntryWidget::onMissionTimeChanged(double value)
{
    Q_UNUSED(value)
    if (m_isLoading) return;
    updateCalculatedProbability();
}

void ProbabilityDataEntryWidget::onFailureRateUnitChanged(const QString &text)
{
    Q_UNUSED(text)
}

void ProbabilityDataEntryWidget::onMissionTimeUnitChanged(const QString &text)
{
    Q_UNUSED(text)
}

void ProbabilityDataEntryWidget::onApplyCurrentClicked()
{
    if (m_currentEventId.isEmpty() || !m_project) return;
    
    saveUiToEvent(m_currentEventId);
    emit dataModified();
    refreshEventList();
}

void ProbabilityDataEntryWidget::onResetCurrentClicked()
{
    if (m_currentEventId.isEmpty()) return;
    loadEventToUi(m_currentEventId);
}

void ProbabilityDataEntryWidget::onScientificNotationToggled(bool checked)
{
    m_useScientificNotation = checked;
    
    if (checked) {
        m_probabilitySpin->setVisible(false);
        m_probabilityLineEdit->setVisible(true);
        m_failureRateSpin->setVisible(false);
        m_failureRateLineEdit->setVisible(true);
        m_missionTimeSpin->setVisible(false);
        m_missionTimeLineEdit->setVisible(true);
        
        if (!m_currentEventId.isEmpty() && m_project) {
            QSharedPointer<Event> event = m_project->event(m_currentEventId);
            if (event) {
                m_probabilityLineEdit->setText(formatScientificNumber(event->probability()));
                m_failureRateLineEdit->setText(formatScientificNumber(event->failureRate()));
                m_missionTimeLineEdit->setText(formatScientificNumber(event->missionTime()));
            }
        }
    } else {
        m_probabilitySpin->setVisible(true);
        m_probabilityLineEdit->setVisible(false);
        m_failureRateSpin->setVisible(true);
        m_failureRateLineEdit->setVisible(false);
        m_missionTimeSpin->setVisible(true);
        m_missionTimeLineEdit->setVisible(false);
    }
}

void ProbabilityDataEntryWidget::loadEventToUi(const QString &eventId)
{
    if (!m_project) return;
    
    QSharedPointer<Event> event = m_project->event(eventId);
    if (!event) return;
    
    m_isLoading = true;
    
    int modeIndex = 0;
    if (event->probabilityInputMode() == Event::ProbabilityInputMode::DirectProbability) {
        modeIndex = m_inputModeCombo->findData(static_cast<int>(Event::ProbabilityInputMode::DirectProbability));
    } else {
        modeIndex = m_inputModeCombo->findData(static_cast<int>(Event::ProbabilityInputMode::FailureRateWithTime));
    }
    if (modeIndex >= 0) {
        m_inputModeCombo->setCurrentIndex(modeIndex);
    }
    
    m_probabilitySpin->setValue(event->probability());
    m_probabilityLineEdit->setText(formatScientificNumber(event->probability()));
    m_failureRateSpin->setValue(event->failureRate());
    m_failureRateLineEdit->setText(formatScientificNumber(event->failureRate()));
    m_missionTimeSpin->setValue(event->missionTime());
    m_missionTimeLineEdit->setText(formatScientificNumber(event->missionTime()));
    
    int unitIndex = m_failureRateUnitCombo->findData(event->failureRateUnit());
    if (unitIndex >= 0) {
        m_failureRateUnitCombo->setCurrentIndex(unitIndex);
    }
    
    int mtUnitIndex = m_missionTimeUnitCombo->findData(event->missionTimeUnit());
    if (mtUnitIndex >= 0) {
        m_missionTimeUnitCombo->setCurrentIndex(mtUnitIndex);
    }
    
    updateCalculatedProbability();
    
    m_isLoading = false;
}

void ProbabilityDataEntryWidget::saveUiToEvent(const QString &eventId)
{
    if (!m_project) return;
    
    QSharedPointer<Event> event = m_project->event(eventId);
    if (!event) return;
    
    int modeData = m_inputModeCombo->currentData().toInt();
    Event::ProbabilityInputMode mode = static_cast<Event::ProbabilityInputMode>(modeData);
    event->setProbabilityInputMode(mode);
    
    if (m_useScientificNotation) {
        event->setProbability(parseScientificNumber(m_probabilityLineEdit->text()));
        event->setFailureRate(parseScientificNumber(m_failureRateLineEdit->text()));
        event->setMissionTime(parseScientificNumber(m_missionTimeLineEdit->text()));
    } else {
        event->setProbability(m_probabilitySpin->value());
        event->setFailureRate(m_failureRateSpin->value());
        event->setMissionTime(m_missionTimeSpin->value());
    }
    
    event->setFailureRateUnit(m_failureRateUnitCombo->currentData().toString());
    event->setMissionTimeUnit(m_missionTimeUnitCombo->currentData().toString());
}

void ProbabilityDataEntryWidget::updateCalculatedProbability()
{
    if (m_currentEventId.isEmpty() || !m_project) {
        m_effectiveProbabilityLabel->setText(tr("有效概率: -"));
        m_calculatedProbabilityLabel->setText("-");
        return;
    }
    
    int modeData = m_inputModeCombo->currentData().toInt();
    Event::ProbabilityInputMode mode = static_cast<Event::ProbabilityInputMode>(modeData);
    
    if (mode == Event::ProbabilityInputMode::DirectProbability) {
        double prob = m_useScientificNotation ? 
            parseScientificNumber(m_probabilityLineEdit->text()) : 
            m_probabilitySpin->value();
        
        if (QuantitativeAnalysis::isValidProbability(prob)) {
            m_effectiveProbabilityLabel->setText(
                tr("有效概率: <font color='green'>%1</font>")
                    .arg(formatScientificNumber(prob, 6)));
        } else if (prob <= 0.0) {
            m_effectiveProbabilityLabel->setText(
                tr("有效概率: <font color='red'>未设置或无效 (≤ 0)</font>"));
        } else {
            m_effectiveProbabilityLabel->setText(
                tr("有效概率: <font color='red'>无效 (≥ 1)</font>"));
        }
        m_calculatedProbabilityLabel->setText("-");
    } else {
        double lambda = m_useScientificNotation ? 
            parseScientificNumber(m_failureRateLineEdit->text()) : 
            m_failureRateSpin->value();
        double t = m_useScientificNotation ? 
            parseScientificNumber(m_missionTimeLineEdit->text()) : 
            m_missionTimeSpin->value();
        
        if (lambda > 0.0 && t > 0.0) {
            double lambda_t = lambda * t;
            double calculatedProb;
            
            if (lambda_t > 700.0) {
                calculatedProb = 1.0;
            } else {
                calculatedProb = 1.0 - std::exp(-lambda_t);
            }
            
            m_calculatedProbabilityLabel->setText(formatScientificNumber(calculatedProb, 6));
            
            if (QuantitativeAnalysis::isValidProbability(calculatedProb)) {
                m_effectiveProbabilityLabel->setText(
                    tr("有效概率: <font color='green'>%1</font>")
                        .arg(formatScientificNumber(calculatedProb, 6)));
            } else {
                m_effectiveProbabilityLabel->setText(
                    tr("有效概率: <font color='red'>无效 (%1)</font>")
                        .arg(formatScientificNumber(calculatedProb, 4)));
            }
        } else {
            m_calculatedProbabilityLabel->setText(tr("失效率和任务时间必须大于0"));
            m_effectiveProbabilityLabel->setText(
                tr("有效概率: <font color='red'>未设置或无效</font>"));
        }
    }
}

QString ProbabilityDataEntryWidget::formatScientificNumber(double value, int precision)
{
    if (value == 0.0) {
        return "0";
    }
    
    double absValue = std::fabs(value);
    if (absValue >= 0.0001 && absValue < 10000.0) {
        return QString::number(value, 'g', precision);
    }
    
    int exponent = static_cast<int>(std::floor(std::log10(absValue)));
    double mantissa = absValue / std::pow(10.0, exponent);
    if (value < 0) {
        mantissa = -mantissa;
    }
    
    return QString("%1e%2").arg(mantissa, 0, 'f', precision - 1).arg(exponent);
}

double ProbabilityDataEntryWidget::parseScientificNumber(const QString &text)
{
    QString trimmed = text.trimmed();
    if (trimmed.isEmpty()) {
        return 0.0;
    }
    
    bool ok;
    double value = trimmed.toDouble(&ok);
    if (ok) {
        return value;
    }
    
    QRegularExpression regex("^([+-]?\\d*\\.?\\d+)([eE][+-]?\\d+)?$");
    QRegularExpressionMatch match = regex.match(trimmed);
    if (match.hasMatch()) {
        QString mantissaStr = match.captured(1);
        QString exponentStr = match.captured(2);
        
        double mantissa = mantissaStr.toDouble();
        if (exponentStr.isEmpty()) {
            return mantissa;
        }
        
        QString expNum = exponentStr.mid(1);
        int exponent = expNum.toInt();
        
        return mantissa * std::pow(10.0, exponent);
    }
    
    return 0.0;
}

QuantitativeAnalysisDialog::QuantitativeAnalysisDialog(QWidget *parent)
    : QDialog(parent)
    , m_project(nullptr)
    , m_qualitativeCompleted(false)
    , m_quantitativeCompleted(false)
{
    setWindowTitle(tr("FTA Quantitative Analysis - 定量分析"));
    setMinimumSize(1100, 750);
    resize(1300, 850);
    
    createUi();
}

QuantitativeAnalysisDialog::~QuantitativeAnalysisDialog()
{
}

void QuantitativeAnalysisDialog::setProject(const QSharedPointer<Project> &project)
{
    m_project = project;
    
    if (m_dataEntryWidget) {
        m_dataEntryWidget->setProject(project);
    }
    
    clearAllDisplays();
    m_qualitativeCompleted = false;
    m_quantitativeCompleted = false;
}

void QuantitativeAnalysisDialog::createUi()
{
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setSpacing(10);
    m_mainLayout->setContentsMargins(15, 15, 15, 15);
    
    QHBoxLayout *topButtonLayout = new QHBoxLayout();
    
    m_runQualitativeButton = new QPushButton(tr("1. 执行定性分析"));
    m_runQualitativeButton->setToolTip(tr("首先执行定性分析获取最小割集"));
    m_runQualitativeButton->setStyleSheet("font-weight: bold; background-color: #e6f7ff;");
    connect(m_runQualitativeButton, &QPushButton::clicked,
            this, &QuantitativeAnalysisDialog::onRunQualitativeAnalysis);
    
    QLabel *arrowLabel1 = new QLabel("→");
    arrowLabel1->setStyleSheet("font-weight: bold; font-size: 14px; color: gray;");
    
    m_runQuantitativeButton = new QPushButton(tr("2. 执行定量分析"));
    m_runQuantitativeButton->setToolTip(tr("在底事件概率录入后执行定量分析"));
    m_runQuantitativeButton->setEnabled(false);
    m_runQuantitativeButton->setStyleSheet("font-weight: bold;");
    connect(m_runQuantitativeButton, &QPushButton::clicked,
            this, &QuantitativeAnalysisDialog::onRunQuantitativeAnalysis);
    
    topButtonLayout->addWidget(m_runQualitativeButton);
    topButtonLayout->addWidget(arrowLabel1);
    topButtonLayout->addWidget(m_runQuantitativeButton);
    topButtonLayout->addStretch();
    
    m_mainLayout->addLayout(topButtonLayout);
    
    m_tabWidget = new QTabWidget(this);
    connect(m_tabWidget, &QTabWidget::currentChanged,
            this, &QuantitativeAnalysisDialog::onTabChanged);
    
    createDataEntryTab();
    createResultsTab();
    createImportanceTab();
    createChartsTab();
    createSummaryTab();
    
    m_mainLayout->addWidget(m_tabWidget, 1);
    
    QHBoxLayout *bottomButtonLayout = new QHBoxLayout();
    
    m_exportPdfButton = new QPushButton(tr("导出PDF"));
    m_exportPdfButton->setToolTip(tr("Export quantitative analysis results to PDF"));
    connect(m_exportPdfButton, &QPushButton::clicked,
            this, &QuantitativeAnalysisDialog::onExportToPdf);
    
    m_reAnalyzeButton = new QPushButton(tr("重新分析"));
    m_reAnalyzeButton->setToolTip(tr("Re-run the quantitative analysis"));
    connect(m_reAnalyzeButton, &QPushButton::clicked,
            this, &QuantitativeAnalysisDialog::onReAnalyze);
    
    bottomButtonLayout->addWidget(m_exportPdfButton);
    bottomButtonLayout->addWidget(m_reAnalyzeButton);
    bottomButtonLayout->addStretch();
    
    m_closeButton = new QPushButton(tr("关闭"));
    connect(m_closeButton, &QPushButton::clicked,
            this, &QuantitativeAnalysisDialog::onClose);
    bottomButtonLayout->addWidget(m_closeButton);
    
    m_mainLayout->addLayout(bottomButtonLayout);
    
    setLayout(m_mainLayout);
}

void QuantitativeAnalysisDialog::createDataEntryTab()
{
    m_dataEntryTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(m_dataEntryTab);
    layout->setContentsMargins(5, 5, 5, 5);
    
    QLabel *infoLabel = new QLabel(tr(
        "<b>数据录入说明:</b><br>"
        "1. 从左侧列表选择底事件<br>"
        "2. 选择输入方式：直接输入概率值 或 失效率+任务时间<br>"
        "3. 输入概率值（有效范围: 0 < P < 1），支持科学计数法如 1e-6<br>"
        "4. 点击「应用」保存修改<br>"
        "5. 至少需要一个有效概率才能执行定量分析"
    ));
    infoLabel->setStyleSheet("background-color: #f0f8ff; padding: 10px; border-radius: 5px;");
    layout->addWidget(infoLabel);
    
    m_dataEntryWidget = new ProbabilityDataEntryWidget();
    layout->addWidget(m_dataEntryWidget, 1);
    
    m_tabWidget->addTab(m_dataEntryTab, tr("数据录入"));
}

void QuantitativeAnalysisDialog::createResultsTab()
{
    m_resultsTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(m_resultsTab);
    layout->setContentsMargins(5, 5, 5, 5);
    layout->setSpacing(10);
    
    QHBoxLayout *statsLayout = new QHBoxLayout();
    
    m_topEventProbLabel = new QLabel(tr("顶事件概率: -"));
    m_topEventProbLabel->setStyleSheet("font-weight: bold; font-size: 13px; color: darkblue;");
    statsLayout->addWidget(m_topEventProbLabel);
    
    m_validEventsLabel = new QLabel(tr("有效事件: -"));
    m_validEventsLabel->setStyleSheet("font-weight: bold; color: darkgreen;");
    statsLayout->addWidget(m_validEventsLabel);
    
    m_invalidEventsLabel = new QLabel(tr("无效事件: -"));
    m_invalidEventsLabel->setStyleSheet("font-weight: bold; color: darkred;");
    statsLayout->addWidget(m_invalidEventsLabel);
    
    statsLayout->addStretch();
    layout->addLayout(statsLayout);
    
    QSplitter *splitter = new QSplitter(Qt::Vertical);
    
    QWidget *summaryWidget = new QWidget();
    QVBoxLayout *summaryLayout = new QVBoxLayout(summaryWidget);
    summaryLayout->setContentsMargins(0, 0, 0, 0);
    
    QLabel *summaryLabel = new QLabel(tr("执行摘要"));
    summaryLabel->setStyleSheet("font-weight: bold;");
    summaryLayout->addWidget(summaryLabel);
    
    m_summaryText = new QTextEdit();
    m_summaryText->setReadOnly(true);
    m_summaryText->setStyleSheet("font-size: 12px;");
    summaryLayout->addWidget(m_summaryText, 1);
    
    splitter->addWidget(summaryWidget);
    
    QWidget *cutSetsWidget = new QWidget();
    QVBoxLayout *cutSetsLayout = new QVBoxLayout(cutSetsWidget);
    cutSetsLayout->setContentsMargins(0, 0, 0, 0);
    
    QLabel *cutSetsLabel = new QLabel(tr("最小割集概率排序"));
    cutSetsLabel->setStyleSheet("font-weight: bold;");
    cutSetsLayout->addWidget(cutSetsLabel);
    
    m_cutSetsTable = new QTableWidget();
    m_cutSetsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_cutSetsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_cutSetsTable->setAlternatingRowColors(true);
    cutSetsLayout->addWidget(m_cutSetsTable, 1);
    
    splitter->addWidget(cutSetsWidget);
    splitter->setSizes(QList<int>() << 250 << 350);
    
    layout->addWidget(splitter, 1);
    
    m_tabWidget->addTab(m_resultsTab, tr("分析结果"));
}

void QuantitativeAnalysisDialog::createImportanceTab()
{
    m_importanceTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(m_importanceTab);
    layout->setContentsMargins(5, 5, 5, 5);
    layout->setSpacing(10);
    
    QHBoxLayout *headerLayout = new QHBoxLayout();
    
    QLabel *typeLabel = new QLabel(tr("重要度类型:"));
    m_importanceTypeCombo = new QComboBox();
    m_importanceTypeCombo->addItem(tr("FV重要度 (Fussell-Vesely)"), 0);
    m_importanceTypeCombo->addItem(tr("概率重要度 (Birnbaum)"), 1);
    m_importanceTypeCombo->addItem(tr("关键重要度 (Criticality)"), 2);
    connect(m_importanceTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &QuantitativeAnalysisDialog::updateImportanceTable);
    connect(m_importanceTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &QuantitativeAnalysisDialog::updateImportanceBarChart);
    
    headerLayout->addWidget(typeLabel);
    headerLayout->addWidget(m_importanceTypeCombo);
    headerLayout->addStretch();
    
    layout->addLayout(headerLayout);
    
    QSplitter *splitter = new QSplitter(Qt::Vertical);
    
    m_importanceTable = new QTableWidget();
    m_importanceTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_importanceTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_importanceTable->setAlternatingRowColors(true);
    splitter->addWidget(m_importanceTable);
    
    m_importanceChartWidget = new QWidget();
    QVBoxLayout *chartLayout = new QVBoxLayout(m_importanceChartWidget);
    chartLayout->setContentsMargins(0, 0, 0, 0);
    
    QChart *chart = new QChart();
    chart->setTitle(tr("重要度排序"));
    m_importanceChartView = new QChartView(chart);
    m_importanceChartView->setRenderHint(QPainter::Antialiasing);
    chartLayout->addWidget(m_importanceChartView);
    
    splitter->addWidget(m_importanceChartWidget);
    splitter->setSizes(QList<int>() << 300 << 300);
    
    layout->addWidget(splitter, 1);
    
    m_tabWidget->addTab(m_importanceTab, tr("重要度分析"));
}

void QuantitativeAnalysisDialog::createChartsTab()
{
    m_chartsTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(m_chartsTab);
    layout->setContentsMargins(5, 5, 5, 5);
    layout->setSpacing(10);
    
    QSplitter *mainSplitter = new QSplitter(Qt::Horizontal);
    
    QWidget *leftWidget = new QWidget();
    QVBoxLayout *leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    
    QLabel *pieLabel = new QLabel(tr("最小割集概率贡献"));
    pieLabel->setStyleSheet("font-weight: bold;");
    leftLayout->addWidget(pieLabel);
    
    QChart *pieChart = new QChart();
    pieChart->setTitle(tr("割集概率分布"));
    m_cutSetPieChartView = new QChartView(pieChart);
    m_cutSetPieChartView->setRenderHint(QPainter::Antialiasing);
    leftLayout->addWidget(m_cutSetPieChartView, 1);
    
    mainSplitter->addWidget(leftWidget);
    
    QWidget *rightWidget = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightWidget);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    
    QLabel *barLabel = new QLabel(tr("割集概率排序 (Top 10)"));
    barLabel->setStyleSheet("font-weight: bold;");
    rightLayout->addWidget(barLabel);
    
    QChart *barChart = new QChart();
    barChart->setTitle(tr("割集概率分布"));
    m_cutSetProbChartView = new QChartView(barChart);
    m_cutSetProbChartView->setRenderHint(QPainter::Antialiasing);
    rightLayout->addWidget(m_cutSetProbChartView, 1);
    
    mainSplitter->addWidget(rightWidget);
    mainSplitter->setSizes(QList<int>() << 400 << 400);
    
    layout->addWidget(mainSplitter, 1);
    
    m_tabWidget->addTab(m_chartsTab, tr("图表分析"));
}

void QuantitativeAnalysisDialog::createSummaryTab()
{
    m_summaryTab = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(m_summaryTab);
    layout->setContentsMargins(5, 5, 5, 5);
    
    QLabel *summaryLabel = new QLabel(tr("定量分析完整报告"));
    summaryLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    layout->addWidget(summaryLabel);
    
    m_detailedSummaryText = new QTextEdit();
    m_detailedSummaryText->setReadOnly(true);
    m_detailedSummaryText->setStyleSheet("font-size: 12px;");
    layout->addWidget(m_detailedSummaryText, 1);
    
    m_tabWidget->addTab(m_summaryTab, tr("完整报告"));
}

void QuantitativeAnalysisDialog::onRunQualitativeAnalysis()
{
    if (!m_project) {
        QMessageBox::warning(this, tr("Error"), tr("No valid project provided."));
        return;
    }
    
    m_qualitativeResult = m_qualitativeEngine.performAnalysis(m_project);
    
    if (m_qualitativeResult.minimalCutSets.isEmpty()) {
        QMessageBox::warning(this, tr("定性分析结果"), 
            tr("未找到有效的最小割集。\n请确保：\n"
               "1. 定义了顶事件\n"
               "2. 顶事件有子事件\n"
               "3. 故障树中有底事件"));
        m_qualitativeCompleted = false;
        m_runQuantitativeButton->setEnabled(false);
        return;
    }
    
    m_qualitativeCompleted = true;
    
    if (m_dataEntryWidget) {
        m_dataEntryWidget->setQualitativeResult(m_qualitativeResult);
    }
    
    m_runQuantitativeButton->setEnabled(true);
    m_runQuantitativeButton->setStyleSheet("font-weight: bold; background-color: #e6fffa;");
    
    QMessageBox::information(this, tr("定性分析完成"), 
        QString(tr("定性分析完成！\n\n"
                   "总底事件数: %1\n"
                   "最小割集数: %2\n"
                   "割集阶数范围: %3 - %4阶\n\n"
                   "请在「数据录入」标签页录入底事件概率，然后执行定量分析。"))
            .arg(m_qualitativeResult.totalBasicEvents)
            .arg(m_qualitativeResult.totalCutSets)
            .arg(m_qualitativeResult.minCutSetOrder)
            .arg(m_qualitativeResult.maxCutSetOrder));
}

void QuantitativeAnalysisDialog::onRunQuantitativeAnalysis()
{
    if (!m_qualitativeCompleted) {
        QMessageBox::warning(this, tr("Error"), tr("请先执行定性分析。"));
        return;
    }
    
    if (m_dataEntryWidget) {
        m_dataEntryWidget->saveAllChanges();
    }
    
    m_quantitativeResult = m_quantitativeEngine.performAnalysis(m_qualitativeResult, m_project);
    
    if (!m_quantitativeResult.isValid) {
        QMessageBox::warning(this, tr("定量分析失败"), 
            tr("定量分析失败：\n%1\n\n"
               "请确保至少有一个底事件设置了有效的概率值（0 < P < 1）。")
                .arg(m_quantitativeResult.errorMessage));
        m_quantitativeCompleted = false;
        return;
    }
    
    m_quantitativeCompleted = true;
    updateAllDisplays();
    
    QMessageBox::information(this, tr("定量分析完成"), 
        QString(tr("定量分析完成！\n\n"
                   "顶事件概率: %1\n"
                   "有效底事件数: %2\n"
                   "无效底事件数: %3"))
            .arg(formatProbabilityForDisplay(m_quantitativeResult.topEventProbabilityValue))
            .arg(m_quantitativeResult.totalValidEvents)
            .arg(m_quantitativeResult.totalInvalidEvents));
}

void QuantitativeAnalysisDialog::onExportToPdf()
{
    if (!m_quantitativeCompleted) {
        QMessageBox::information(this, tr("Information"), 
            tr("请先执行定量分析。"));
        return;
    }
    
    QString defaultFileName = QString("FTA_Quantitative_Analysis_%1.pdf")
        .arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss"));
    
    QString filePath = QFileDialog::getSaveFileName(
        this,
        tr("Export to PDF"),
        defaultFileName,
        tr("PDF Files (*.pdf)")
    );
    
    if (filePath.isEmpty()) {
        return;
    }
    
    if (!filePath.toLower().endsWith(".pdf")) {
        filePath += ".pdf";
    }
    
    if (generatePdf(filePath)) {
        QMessageBox::information(this, tr("Success"), 
            tr("PDF exported successfully:\n%1").arg(filePath));
    } else {
        QMessageBox::critical(this, tr("Error"), 
            tr("Failed to export PDF. Please check file permissions."));
    }
}

void QuantitativeAnalysisDialog::onReAnalyze()
{
    if (m_qualitativeCompleted && m_project) {
        onRunQuantitativeAnalysis();
    } else {
        QMessageBox::information(this, tr("Information"), 
            tr("请先执行定性分析。"));
    }
}

void QuantitativeAnalysisDialog::onClose()
{
    accept();
}

void QuantitativeAnalysisDialog::onTabChanged(int index)
{
    Q_UNUSED(index)
}

void QuantitativeAnalysisDialog::updateAllDisplays()
{
    if (!m_quantitativeCompleted) {
        clearAllDisplays();
        return;
    }
    
    m_topEventProbLabel->setText(tr("顶事件概率: %1")
        .arg(formatProbabilityForDisplay(m_quantitativeResult.topEventProbabilityValue)));
    
    m_validEventsLabel->setText(tr("有效事件: %1").arg(m_quantitativeResult.totalValidEvents));
    
    if (m_quantitativeResult.totalInvalidEvents > 0) {
        m_invalidEventsLabel->setText(tr("无效事件: %1 ⚠").arg(m_quantitativeResult.totalInvalidEvents));
    } else {
        m_invalidEventsLabel->setText(tr("无效事件: 0"));
    }
    
    updateExecutiveSummary();
    updateCutSetsTable();
    updateImportanceTable();
    updateImportanceBarChart();
    updateCutSetContributionPieChart();
    updateCutSetProbabilityChart();
}

void QuantitativeAnalysisDialog::updateExecutiveSummary()
{
    if (!m_quantitativeCompleted) {
        m_summaryText->clear();
        m_detailedSummaryText->clear();
        return;
    }
    
    QString summary;
    
    summary += QString("<h2>定量分析执行摘要</h2>\n\n");
    summary += QString("<p><strong>项目名称:</strong> %1</p>\n")
        .arg(m_project ? m_project->name() : "Unknown");
    summary += QString("<p><strong>分析时间:</strong> %1</p>\n\n")
        .arg(m_quantitativeResult.analysisTime.toString("yyyy-MM-dd hh:mm:ss"));
    
    summary += QString("<h3>一、顶事件概率</h3>\n");
    summary += QString("<p style='font-size: 16px; font-weight: bold; color: darkblue;'>"
        "P(T) = %1</p>\n")
        .arg(formatProbabilityForDisplay(m_quantitativeResult.topEventProbabilityValue));
    
    summary += QString("<p>计算方法: 基于最小割集的一阶近似算法</p>\n");
    summary += QString("<p>P(T) ≈ Σ P(C<sub>i</sub>)，其中 C<sub>i</sub> 为最小割集</p>\n\n");
    
    summary += QString("<h3>二、数据统计</h3>\n");
    summary += QString("<ul>\n");
    summary += QString("<li>总最小割集数: <strong>%1</strong></li>\n")
        .arg(m_quantitativeResult.cutSetsWithProbability.size());
    summary += QString("<li>有效底事件数: <strong>%1</strong></li>\n")
        .arg(m_quantitativeResult.totalValidEvents);
    if (m_quantitativeResult.totalInvalidEvents > 0) {
        summary += QString("<li style='color: red;'>无效底事件数: <strong>%1</strong> (概率为0或不在有效范围内)</li>\n")
            .arg(m_quantitativeResult.totalInvalidEvents);
    }
    summary += QString("</ul>\n\n");
    
    if (!m_quantitativeResult.importanceResults.isEmpty()) {
        summary += QString("<h3>三、关键底事件 (按FV重要度)</h3>\n");
        summary += QString("<p>FV重要度 = 包含该事件的割集概率之和 / 顶事件概率</p>\n");
        summary += QString("<table border='1' cellpadding='5' cellspacing='0'>\n");
        summary += QString("<tr bgcolor='#e0e0e0'>"
            "<th>排名</th><th>事件名称</th><th>FV重要度</th><th>概率</th></tr>\n");
        
        QList<EventImportanceResult> sortedByFv = m_quantitativeResult.importanceResults;
        std::sort(sortedByFv.begin(), sortedByFv.end(),
            [](const EventImportanceResult &a, const EventImportanceResult &b) {
                return a.fvImportanceValue > b.fvImportanceValue;
            });
        
        int displayCount = qMin(5, sortedByFv.size());
        for (int i = 0; i < displayCount; ++i) {
            const EventImportanceResult &result = sortedByFv[i];
            QString bgColor = (i < 3) ? "#fff0f0" : "#ffffff";
            summary += QString("<tr bgcolor='%1'>"
                "<td align='center'>%2</td><td>%3</td>"
                "<td align='center'>%4</td><td align='center'>%5</td></tr>\n")
                .arg(bgColor)
                .arg(result.fvImportanceRank)
                .arg(result.eventName)
                .arg(formatImportanceForDisplay(result.fvImportanceValue))
                .arg(formatProbabilityForDisplay(result.eventProbability));
        }
        summary += QString("</table>\n\n");
    }
    
    m_summaryText->setHtml(summary);
    m_detailedSummaryText->setHtml(summary);
}

void QuantitativeAnalysisDialog::updateCutSetsTable()
{
    if (!m_quantitativeCompleted) {
        m_cutSetsTable->clear();
        m_cutSetsTable->setRowCount(0);
        return;
    }
    
    m_cutSetsTable->clear();
    m_cutSetsTable->setColumnCount(5);
    m_cutSetsTable->setRowCount(m_quantitativeResult.cutSetsWithProbability.size());
    
    QStringList headers;
    headers << tr("概率排名") << tr("阶数") << tr("包含的底事件") 
            << tr("概率") << tr("贡献占比");
    m_cutSetsTable->setHorizontalHeaderLabels(headers);
    
    for (int i = 0; i < m_quantitativeResult.cutSetsWithProbability.size(); ++i) {
        const MinimalCutSetWithProbability &cutSet = m_quantitativeResult.cutSetsWithProbability[i];
        
        QTableWidgetItem *rankItem = new QTableWidgetItem(QString::number(cutSet.rankByProbability));
        rankItem->setTextAlignment(Qt::AlignCenter);
        m_cutSetsTable->setItem(i, 0, rankItem);
        
        QTableWidgetItem *orderItem = new QTableWidgetItem(QString::number(cutSet.order));
        orderItem->setTextAlignment(Qt::AlignCenter);
        if (cutSet.order == 1) {
            orderItem->setBackground(QBrush(QColor(255, 200, 200)));
            orderItem->setForeground(QBrush(QColor(150, 0, 0)));
            orderItem->setFont(QFont("", -1, QFont::Bold));
        } else if (cutSet.order == 2) {
            orderItem->setBackground(QBrush(QColor(255, 240, 200)));
            orderItem->setForeground(QBrush(QColor(150, 100, 0)));
        }
        m_cutSetsTable->setItem(i, 1, orderItem);
        
        QString eventsText = cutSet.basicEventNames.join(" ∧ ");
        QTableWidgetItem *eventsItem = new QTableWidgetItem(eventsText);
        m_cutSetsTable->setItem(i, 2, eventsItem);
        
        QTableWidgetItem *probItem = new QTableWidgetItem(
            formatProbabilityForDisplay(cutSet.probabilityValue));
        probItem->setTextAlignment(Qt::AlignCenter);
        m_cutSetsTable->setItem(i, 3, probItem);
        
        double contribution = 0.0;
        if (m_quantitativeResult.topEventProbabilityValue > 0) {
            contribution = cutSet.probabilityValue / m_quantitativeResult.topEventProbabilityValue * 100.0;
        }
        QTableWidgetItem *contribItem = new QTableWidgetItem(
            QString("%1%").arg(contribution, 0, 'f', 2));
        contribItem->setTextAlignment(Qt::AlignCenter);
        m_cutSetsTable->setItem(i, 4, contribItem);
    }
    
    m_cutSetsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_cutSetsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_cutSetsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_cutSetsTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_cutSetsTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    m_cutSetsTable->resizeRowsToContents();
}

void QuantitativeAnalysisDialog::updateImportanceTable()
{
    if (!m_quantitativeCompleted) {
        m_importanceTable->clear();
        m_importanceTable->setRowCount(0);
        return;
    }
    
    int importanceType = m_importanceTypeCombo->currentData().toInt();
    
    QList<EventImportanceResult> sortedResults = m_quantitativeResult.importanceResults;
    
    switch (importanceType) {
        case 0: 
            std::sort(sortedResults.begin(), sortedResults.end(),
                [](const EventImportanceResult &a, const EventImportanceResult &b) {
                    return a.fvImportanceValue > b.fvImportanceValue;
                });
            break;
        case 1: 
            std::sort(sortedResults.begin(), sortedResults.end(),
                [](const EventImportanceResult &a, const EventImportanceResult &b) {
                    return a.probabilityImportanceValue > b.probabilityImportanceValue;
                });
            break;
        case 2: 
            std::sort(sortedResults.begin(), sortedResults.end(),
                [](const EventImportanceResult &a, const EventImportanceResult &b) {
                    return a.criticalImportanceValue > b.criticalImportanceValue;
                });
            break;
    }
    
    m_importanceTable->clear();
    m_importanceTable->setColumnCount(7);
    m_importanceTable->setRowCount(sortedResults.size());
    
    QStringList headers;
    headers << tr("排名") << tr("事件名称") << tr("底事件概率") 
            << tr("FV重要度") << tr("概率重要度") << tr("关键重要度")
            << tr("包含的割集数");
    m_importanceTable->setHorizontalHeaderLabels(headers);
    
    for (int i = 0; i < sortedResults.size(); ++i) {
        const EventImportanceResult &result = sortedResults[i];
        
        int displayRank = 0;
        switch (importanceType) {
            case 0: displayRank = result.fvImportanceRank; break;
            case 1: displayRank = result.probabilityImportanceRank; break;
            case 2: displayRank = result.criticalImportanceRank; break;
        }
        
        QTableWidgetItem *rankItem = new QTableWidgetItem(QString::number(displayRank));
        rankItem->setTextAlignment(Qt::AlignCenter);
        if (displayRank <= 3) {
            rankItem->setBackground(QBrush(QColor(255, 240, 200)));
            rankItem->setFont(QFont("", -1, QFont::Bold));
        }
        m_importanceTable->setItem(i, 0, rankItem);
        
        QTableWidgetItem *nameItem = new QTableWidgetItem(result.eventName);
        m_importanceTable->setItem(i, 1, nameItem);
        
        QTableWidgetItem *probItem = new QTableWidgetItem(
            formatProbabilityForDisplay(result.eventProbability));
        probItem->setTextAlignment(Qt::AlignCenter);
        m_importanceTable->setItem(i, 2, probItem);
        
        QTableWidgetItem *fvItem = new QTableWidgetItem(
            formatImportanceForDisplay(result.fvImportanceValue));
        fvItem->setTextAlignment(Qt::AlignCenter);
        m_importanceTable->setItem(i, 3, fvItem);
        
        QTableWidgetItem *probImpItem = new QTableWidgetItem(
            formatImportanceForDisplay(result.probabilityImportanceValue));
        probImpItem->setTextAlignment(Qt::AlignCenter);
        m_importanceTable->setItem(i, 4, probImpItem);
        
        QTableWidgetItem *critItem = new QTableWidgetItem(
            formatImportanceForDisplay(result.criticalImportanceValue));
        critItem->setTextAlignment(Qt::AlignCenter);
        m_importanceTable->setItem(i, 5, critItem);
        
        QTableWidgetItem *countItem = new QTableWidgetItem(
            QString::number(result.containingCutSetNames.size()));
        countItem->setTextAlignment(Qt::AlignCenter);
        m_importanceTable->setItem(i, 6, countItem);
    }
    
    m_importanceTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_importanceTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_importanceTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_importanceTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_importanceTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    m_importanceTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::ResizeToContents);
    m_importanceTable->horizontalHeader()->setSectionResizeMode(6, QHeaderView::ResizeToContents);
    m_importanceTable->resizeRowsToContents();
}

void QuantitativeAnalysisDialog::updateImportanceBarChart()
{
    if (!m_quantitativeCompleted || !m_importanceChartView) {
        return;
    }
    
    int importanceType = m_importanceTypeCombo->currentData().toInt();
    
    QList<EventImportanceResult> sortedResults = m_quantitativeResult.importanceResults;
    
    switch (importanceType) {
        case 0: 
            std::sort(sortedResults.begin(), sortedResults.end(),
                [](const EventImportanceResult &a, const EventImportanceResult &b) {
                    return a.fvImportanceValue > b.fvImportanceValue;
                });
            break;
        case 1: 
            std::sort(sortedResults.begin(), sortedResults.end(),
                [](const EventImportanceResult &a, const EventImportanceResult &b) {
                    return a.probabilityImportanceValue > b.probabilityImportanceValue;
                });
            break;
        case 2: 
            std::sort(sortedResults.begin(), sortedResults.end(),
                [](const EventImportanceResult &a, const EventImportanceResult &b) {
                    return a.criticalImportanceValue > b.criticalImportanceValue;
                });
            break;
    }
    
    QChart *chart = m_importanceChartView->chart();
    
    QList<QAbstractSeries *> seriesList = chart->series();
    for (QAbstractSeries *s : seriesList) {
        chart->removeSeries(s);
        delete s;
    }
    
    QList<QAbstractAxis *> axes = chart->axes();
    for (QAbstractAxis *axis : axes) {
        chart->removeAxis(axis);
        delete axis;
    }
    
    int displayCount = qMin(10, sortedResults.size());
    if (displayCount == 0) return;
    
    QHorizontalBarSeries *series = new QHorizontalBarSeries();
    QBarSet *barSet = new QBarSet(tr("重要度值"));
    
    QList<QColor> colors;
    colors << QColor(255, 100, 100) << QColor(255, 150, 100) 
           << QColor(255, 200, 100) << QColor(255, 220, 100)
           << QColor(200, 255, 150) << QColor(150, 255, 150)
           << QColor(100, 200, 255) << QColor(100, 150, 255)
           << QColor(150, 100, 255) << QColor(200, 100, 255);
    
    QStringList categories;
    double maxValue = 0.0;
    
    for (int i = displayCount - 1; i >= 0; --i) {
        const EventImportanceResult &result = sortedResults[i];
        double value = 0.0;
        
        switch (importanceType) {
            case 0: value = result.fvImportanceValue; break;
            case 1: value = result.probabilityImportanceValue; break;
            case 2: value = result.criticalImportanceValue; break;
        }
        
        *barSet << value;
        if (value > maxValue) maxValue = value;
        
        int rank = 0;
        switch (importanceType) {
            case 0: rank = result.fvImportanceRank; break;
            case 1: rank = result.probabilityImportanceRank; break;
            case 2: rank = result.criticalImportanceRank; break;
        }
        categories << QString("#%1 %2").arg(rank).arg(result.eventName.left(20));
    }
    
    series->append(barSet);
    chart->addSeries(series);
    
    QBarCategoryAxis *axisY = new QBarCategoryAxis();
    axisY->append(categories);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    
    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText(tr("重要度值"));
    axisX->setLabelFormat("%.4f");
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    
    QString title;
    switch (importanceType) {
        case 0: title = tr("Top %1 底事件FV重要度排序").arg(displayCount); break;
        case 1: title = tr("Top %1 底事件概率重要度排序").arg(displayCount); break;
        case 2: title = tr("Top %1 底事件关键重要度排序").arg(displayCount); break;
    }
    chart->setTitle(title);
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    
    m_importanceChartView->setChart(chart);
}

void QuantitativeAnalysisDialog::updateCutSetContributionPieChart()
{
    if (!m_quantitativeCompleted || !m_cutSetPieChartView) {
        return;
    }
    
    QChart *chart = m_cutSetPieChartView->chart();
    
    QList<QAbstractSeries *> seriesList = chart->series();
    for (QAbstractSeries *s : seriesList) {
        chart->removeSeries(s);
        delete s;
    }
    
    if (m_quantitativeResult.cutSetsWithProbability.isEmpty()) {
        return;
    }
    
    QPieSeries *series = new QPieSeries();
    
    QList<MinimalCutSetWithProbability> sortedCutSets = m_quantitativeResult.cutSetsWithProbability;
    std::sort(sortedCutSets.begin(), sortedCutSets.end(),
        [](const MinimalCutSetWithProbability &a, const MinimalCutSetWithProbability &b) {
            return a.probabilityValue > b.probabilityValue;
        });
    
    int displayCount = qMin(8, sortedCutSets.size());
    double othersProbability = 0.0;
    
    QList<QColor> colors;
    colors << QColor(255, 100, 100) << QColor(255, 150, 100) 
           << QColor(255, 200, 100) << QColor(200, 255, 150)
           << QColor(150, 255, 150) << QColor(100, 200, 255)
           << QColor(100, 150, 255) << QColor(150, 100, 255);
    
    for (int i = 0; i < sortedCutSets.size(); ++i) {
        const MinimalCutSetWithProbability &cutSet = sortedCutSets[i];
        
        if (i < displayCount) {
            QString label = QString("C%1 (%2阶)").arg(i + 1).arg(cutSet.order);
            QPieSlice *slice = series->append(label, cutSet.probabilityValue);
            if (i < colors.size()) {
                slice->setBrush(colors[i]);
            }
            if (i == 0) {
                slice->setExploded(true);
            }
        } else {
            othersProbability += cutSet.probabilityValue;
        }
    }
    
    if (sortedCutSets.size() > displayCount && othersProbability > 0) {
        QPieSlice *othersSlice = series->append(tr("其他"), othersProbability);
        othersSlice->setBrush(QColor(200, 200, 200));
    }
    
    chart->addSeries(series);
    chart->setTitle(tr("最小割集概率贡献分布"));
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignRight);
    
    m_cutSetPieChartView->setChart(chart);
}

void QuantitativeAnalysisDialog::updateCutSetProbabilityChart()
{
    if (!m_quantitativeCompleted || !m_cutSetProbChartView) {
        return;
    }
    
    QChart *chart = m_cutSetProbChartView->chart();
    
    QList<QAbstractSeries *> seriesList = chart->series();
    for (QAbstractSeries *s : seriesList) {
        chart->removeSeries(s);
        delete s;
    }
    
    QList<QAbstractAxis *> axes = chart->axes();
    for (QAbstractAxis *axis : axes) {
        chart->removeAxis(axis);
        delete axis;
    }
    
    QList<MinimalCutSetWithProbability> sortedCutSets = m_quantitativeResult.cutSetsWithProbability;
    std::sort(sortedCutSets.begin(), sortedCutSets.end(),
        [](const MinimalCutSetWithProbability &a, const MinimalCutSetWithProbability &b) {
            return a.probabilityValue > b.probabilityValue;
        });
    
    int displayCount = qMin(10, sortedCutSets.size());
    if (displayCount == 0) return;
    
    QHorizontalBarSeries *series = new QHorizontalBarSeries();
    QBarSet *barSet = new QBarSet(tr("割集概率"));
    
    QList<QColor> colors;
    colors << QColor(255, 100, 100) << QColor(255, 150, 100) 
           << QColor(255, 200, 100) << QColor(255, 220, 100)
           << QColor(200, 255, 150) << QColor(150, 255, 150)
           << QColor(100, 200, 255) << QColor(100, 150, 255)
           << QColor(150, 100, 255) << QColor(200, 100, 255);
    
    QStringList categories;
    
    for (int i = displayCount - 1; i >= 0; --i) {
        const MinimalCutSetWithProbability &cutSet = sortedCutSets[i];
        *barSet << cutSet.probabilityValue;
        categories << QString("C%1 (%2阶)").arg(i + 1).arg(cutSet.order);
    }
    
    series->append(barSet);
    chart->addSeries(series);
    
    QBarCategoryAxis *axisY = new QBarCategoryAxis();
    axisY->append(categories);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    
    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText(tr("概率值"));
    axisX->setLabelFormat("%.2e");
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    
    chart->setTitle(tr("Top %1 最小割集概率排序").arg(displayCount));
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    
    m_cutSetProbChartView->setChart(chart);
}

QString QuantitativeAnalysisDialog::formatProbabilityForDisplay(double value)
{
    return QuantitativeAnalysis::formatProbability(value, 4);
}

QString QuantitativeAnalysisDialog::formatImportanceForDisplay(double value)
{
    if (value == 0.0 || NumberUtils::isNearZero(value)) {
        return "0";
    }
    
    if (value > 1.0) {
        value = 1.0;
    }
    
    if (value >= 0.001 && value <= 1.0) {
        return QString::number(value, 'f', 4);
    }
    
    ScientificNumber sci = NumberUtils::toScientific(value);
    return sci.toString(3);
}

void QuantitativeAnalysisDialog::clearAllDisplays()
{
    m_topEventProbLabel->setText(tr("顶事件概率: -"));
    m_validEventsLabel->setText(tr("有效事件: -"));
    m_invalidEventsLabel->setText(tr("无效事件: -"));
    
    m_summaryText->clear();
    m_detailedSummaryText->clear();
    
    m_cutSetsTable->clear();
    m_cutSetsTable->setRowCount(0);
    m_cutSetsTable->setColumnCount(0);
    
    m_importanceTable->clear();
    m_importanceTable->setRowCount(0);
    m_importanceTable->setColumnCount(0);
    
    if (m_importanceChartView) {
        QChart *chart = m_importanceChartView->chart();
        QList<QAbstractSeries *> seriesList = chart->series();
        for (QAbstractSeries *s : seriesList) {
            chart->removeSeries(s);
            delete s;
        }
        chart->setTitle(tr("重要度排序"));
    }
    
    if (m_cutSetPieChartView) {
        QChart *chart = m_cutSetPieChartView->chart();
        QList<QAbstractSeries *> seriesList = chart->series();
        for (QAbstractSeries *s : seriesList) {
            chart->removeSeries(s);
            delete s;
        }
        chart->setTitle(tr("割集概率分布"));
    }
    
    if (m_cutSetProbChartView) {
        QChart *chart = m_cutSetProbChartView->chart();
        QList<QAbstractSeries *> seriesList = chart->series();
        for (QAbstractSeries *s : seriesList) {
            chart->removeSeries(s);
            delete s;
        }
        chart->setTitle(tr("割集概率分布"));
    }
}

bool QuantitativeAnalysisDialog::generatePdf(const QString &filePath)
{
    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);
    printer.setPageSize(QPrinter::A4);
    printer.setPageOrientation(QPageLayout::Portrait);
    printer.setPageMargins(QMarginsF(20, 25, 20, 20), QPageLayout::Millimeter);
    
    QPainter painter;
    if (!painter.begin(&printer)) {
        return false;
    }
    
    int pageWidth = printer.width();
    int pageHeight = printer.height();
    
    double mmToPx = pageWidth / 170.0;
    
    int marginX = static_cast<int>(20 * mmToPx);
    int marginY = static_cast<int>(25 * mmToPx);
    int contentWidth = pageWidth - 2 * marginX;
    int currentY = marginY;
    
    QFont titleFont("Microsoft YaHei", static_cast<int>(16 * mmToPx / 3.0), QFont::Bold);
    QFont sectionFont("Microsoft YaHei", static_cast<int>(12 * mmToPx / 3.0), QFont::Bold);
    QFont subsectionFont("Microsoft YaHei", static_cast<int>(11 * mmToPx / 3.0), QFont::Bold);
    QFont normalFont("Microsoft YaHei", static_cast<int>(10 * mmToPx / 3.0));
    QFont smallFont("Microsoft YaHei", static_cast<int>(9 * mmToPx / 3.0));
    QFont tableHeaderFont("Microsoft YaHei", static_cast<int>(9 * mmToPx / 3.0), QFont::Bold);
    
    int lineHeight = static_cast<int>(8 * mmToPx);
    int sectionSpacing = static_cast<int>(5 * mmToPx);
    int tableRowHeight = static_cast<int>(8 * mmToPx);
    int chartBarHeight = static_cast<int>(7 * mmToPx);
    int chartBarSpacing = static_cast<int>(3 * mmToPx);
    
    auto checkPageBreak = [&](int requiredHeight) {
        if (currentY + requiredHeight > pageHeight - marginY - static_cast<int>(15 * mmToPx)) {
            printer.newPage();
            currentY = marginY;
            return true;
        }
        return false;
    };
    
    auto drawSectionTitle = [&](const QString &title) {
        checkPageBreak(static_cast<int>(15 * mmToPx));
        painter.setFont(sectionFont);
        painter.setPen(QPen(QColor(0, 80, 160), static_cast<int>(0.5 * mmToPx)));
        
        int titleHeight = static_cast<int>(10 * mmToPx);
        painter.drawText(marginX, currentY, contentWidth, titleHeight, 
            Qt::AlignLeft | Qt::AlignVCenter, title);
        currentY += titleHeight + sectionSpacing;
        
        painter.setPen(QPen(QColor(200, 200, 200), static_cast<int>(0.2 * mmToPx)));
        painter.drawLine(marginX, currentY, marginX + contentWidth, currentY);
        currentY += static_cast<int>(2 * mmToPx);
        
        painter.setPen(QPen(Qt::black, 1));
        painter.setFont(normalFont);
    };
    
    auto drawSubsectionTitle = [&](const QString &title) {
        checkPageBreak(static_cast<int>(12 * mmToPx));
        painter.setFont(subsectionFont);
        painter.setPen(QPen(QColor(60, 60, 60), 1));
        
        int titleHeight = static_cast<int>(8 * mmToPx);
        painter.drawText(marginX + static_cast<int>(5 * mmToPx), currentY, 
            contentWidth - static_cast<int>(5 * mmToPx), titleHeight, 
            Qt::AlignLeft | Qt::AlignVCenter, title);
        currentY += titleHeight + static_cast<int>(3 * mmToPx);
        
        painter.setPen(QPen(Qt::black, 1));
        painter.setFont(normalFont);
    };
    
    auto drawParagraph = [&](const QString &text, int indentPx = 0) {
        checkPageBreak(static_cast<int>(15 * mmToPx));
        painter.setFont(normalFont);
        
        QRect textRect(marginX + indentPx, currentY, contentWidth - indentPx, 
            static_cast<int>(50 * mmToPx));
        QRect boundingRect = painter.boundingRect(textRect, 
            Qt::TextWordWrap | Qt::AlignLeft, text);
        painter.drawText(boundingRect, Qt::TextWordWrap | Qt::AlignLeft, text);
        currentY = boundingRect.bottom() + lineHeight / 2;
    };
    
    auto drawTableRow = [&](int y, const QList<int> &colWidths, 
        const QStringList &texts, bool isHeader = false, 
        const QList<QColor> &textColors = QList<QColor>()) {
        
        int x = marginX;
        for (int i = 0; i < colWidths.size(); ++i) {
            int width = colWidths[i];
            
            if (isHeader) {
                painter.setBrush(QBrush(QColor(220, 230, 240)));
            } else if (i == 0 && !isHeader) {
                if ((y - currentY) / tableRowHeight % 2 == 0) {
                    painter.setBrush(QBrush(QColor(248, 248, 248)));
                } else {
                    painter.setBrush(Qt::NoBrush);
                }
            }
            
            painter.setPen(QPen(Qt::black, static_cast<int>(0.1 * mmToPx)));
            painter.drawRect(x, y, width, tableRowHeight);
            painter.setBrush(Qt::NoBrush);
            
            if (i < texts.size()) {
                if (isHeader) {
                    painter.setFont(tableHeaderFont);
                } else {
                    painter.setFont(normalFont);
                }
                
                if (i < textColors.size() && textColors[i].isValid()) {
                    painter.setPen(QPen(textColors[i], 1));
                } else {
                    painter.setPen(QPen(Qt::black, 1));
                }
                
                int alignment = Qt::AlignVCenter;
                if (i == 0 || i == 2 || i == 3 || i == 4) {
                    alignment |= Qt::AlignHCenter;
                } else {
                    alignment |= Qt::AlignLeft;
                }
                
                int padding = static_cast<int>(1 * mmToPx);
                painter.drawText(x + padding, y, width - 2 * padding, tableRowHeight, 
                    alignment | Qt::TextSingleLine, texts[i]);
            }
            
            x += width;
        }
    };
    
    painter.setFont(titleFont);
    painter.setPen(QPen(QColor(0, 50, 100), 2));
    
    int titleHeight = static_cast<int>(15 * mmToPx);
    painter.drawText(marginX, currentY, contentWidth, titleHeight, 
        Qt::AlignCenter | Qt::AlignVCenter, 
        tr("FTA 定量分析报告"));
    currentY += titleHeight + static_cast<int>(3 * mmToPx);
    
    painter.setPen(QPen(QColor(180, 180, 180), static_cast<int>(0.3 * mmToPx)));
    painter.drawLine(marginX, currentY, marginX + contentWidth, currentY);
    currentY += static_cast<int>(5 * mmToPx);
    
    painter.setFont(smallFont);
    painter.setPen(QPen(QColor(100, 100, 100), 1));
    
    QString dateText = tr("生成时间: %1").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    painter.drawText(marginX, currentY, contentWidth, lineHeight, 
        Qt::AlignRight, dateText);
    currentY += lineHeight;
    
    if (m_project) {
        painter.setFont(normalFont);
        painter.setPen(QPen(Qt::black, 1));
        
        QString projectText = tr("项目名称: %1").arg(m_project->name());
        painter.drawText(marginX, currentY, contentWidth, lineHeight, 
            Qt::AlignLeft, projectText);
        currentY += lineHeight;
        
        if (!m_project->equipmentName().isEmpty()) {
            QString equipText = tr("设备名称: %1").arg(m_project->equipmentName());
            painter.drawText(marginX, currentY, contentWidth, lineHeight, 
                Qt::AlignLeft, equipText);
            currentY += lineHeight;
        }
    }
    
    currentY += static_cast<int>(5 * mmToPx);
    painter.setPen(QPen(QColor(180, 180, 180), static_cast<int>(0.3 * mmToPx)));
    painter.drawLine(marginX, currentY, marginX + contentWidth, currentY);
    currentY += static_cast<int>(8 * mmToPx);
    
    drawSectionTitle(tr("一、执行摘要"));
    
    QString summaryText = QString(
        "本次定量分析基于最小割集的一阶近似算法，主要结果如下：\n"
        "• 顶事件概率: %1\n"
        "• 有效底事件数: %2\n"
        "• 无效底事件数: %3\n"
        "• 最小割集数: %4")
        .arg(formatProbabilityForDisplay(m_quantitativeResult.topEventProbabilityValue))
        .arg(m_quantitativeResult.totalValidEvents)
        .arg(m_quantitativeResult.totalInvalidEvents)
        .arg(m_quantitativeResult.cutSetsWithProbability.size());
    
    drawParagraph(summaryText);
    
    QString methodText = QString(
        "计算方法说明：\n"
        "本次分析采用「基于最小割集的一阶近似算法」，即：\n"
        "P(T) ≈ Σ P(Cᵢ)，其中 Cᵢ 为最小割集，P(Cᵢ) 为该割集的概率。\n"
        "单个割集概率 = 其包含底事件概率的乘积。\n\n"
        "重要度指标说明：\n"
        "• 概率重要度 (Birnbaum): I_P(xᵢ) = P(T|xᵢ=1) - P(T|xᵢ=0)\n"
        "• FV重要度 (Fussell-Vesely): 包含xᵢ的所有最小割集概率之和 / 顶事件概率\n"
        "• 关键重要度: I_C = (P(xᵢ) / P(T)) × I_P(xᵢ)");
    
    drawParagraph(methodText);
    
    drawSectionTitle(tr("二、顶事件概率"));
    
    QString topProbText = QString(
        "顶事件概率计算结果：\n\n"
        "P(T) = %1\n\n"
        "这表示在给定的底事件概率条件下，顶事件发生的概率约为 %2。")
        .arg(formatProbabilityForDisplay(m_quantitativeResult.topEventProbabilityValue))
        .arg(formatProbabilityForDisplay(m_quantitativeResult.topEventProbabilityValue));
    
    drawParagraph(topProbText);
    
    drawSectionTitle(tr("三、最小割集概率分布"));
    
    QString cutSetIntro = QString(
        "共识别 %1 个最小割集。以下是按概率排序的关键割集：")
        .arg(m_quantitativeResult.cutSetsWithProbability.size());
    
    drawParagraph(cutSetIntro);
    
    if (!m_quantitativeResult.cutSetsWithProbability.isEmpty()) {
        checkPageBreak(static_cast<int>(40 * mmToPx));
        
        QList<int> colWidths;
        int col1 = static_cast<int>(20 * mmToPx);
        int col2 = static_cast<int>(15 * mmToPx);
        int col3 = static_cast<int>(75 * mmToPx);
        int col4 = static_cast<int>(35 * mmToPx);
        int col5 = static_cast<int>(25 * mmToPx);
        colWidths << col1 << col2 << col3 << col4 << col5;
        
        QStringList headerTexts;
        headerTexts << tr("排名") << tr("阶数") << tr("包含的底事件") << tr("概率") << tr("贡献占比");
        drawTableRow(currentY, colWidths, headerTexts, true);
        currentY += tableRowHeight;
        
        int displayCount = qMin(15, m_quantitativeResult.cutSetsWithProbability.size());
        for (int i = 0; i < displayCount; ++i) {
            const MinimalCutSetWithProbability &cutSet = m_quantitativeResult.cutSetsWithProbability[i];
            
            if (checkPageBreak(tableRowHeight + static_cast<int>(5 * mmToPx))) {
                drawTableRow(currentY, colWidths, headerTexts, true);
                currentY += tableRowHeight;
            }
            
            double contribution = 0.0;
            if (m_quantitativeResult.topEventProbabilityValue > 0) {
                contribution = cutSet.probabilityValue / m_quantitativeResult.topEventProbabilityValue * 100.0;
            }
            
            QStringList rowTexts;
            rowTexts << QString::number(cutSet.rankByProbability);
            rowTexts << QString::number(cutSet.order);
            rowTexts << cutSet.basicEventNames.join(" ∧ ");
            rowTexts << formatProbabilityForDisplay(cutSet.probabilityValue);
            rowTexts << QString("%1%").arg(contribution, 0, 'f', 1);
            
            QList<QColor> textColors;
            textColors << QColor();
            if (cutSet.order == 1) {
                textColors << QColor(200, 0, 0);
            } else if (cutSet.order == 2) {
                textColors << QColor(200, 150, 0);
            } else {
                textColors << QColor();
            }
            textColors << QColor() << QColor() << QColor();
            
            drawTableRow(currentY, colWidths, rowTexts, false, textColors);
            currentY += tableRowHeight;
        }
        
        if (m_quantitativeResult.cutSetsWithProbability.size() > 15) {
            currentY += lineHeight;
            drawParagraph(QString("... 还有 %1 个割集未显示，请查看软件界面获取完整列表。")
                .arg(m_quantitativeResult.cutSetsWithProbability.size() - 15));
        }
    }
    
    drawSectionTitle(tr("四、重要度分析"));
    
    QString importanceIntro = QString(
        "重要度分析用于评估各底事件对顶事件的影响程度。\n"
        "以下是按FV重要度排序的关键底事件：");
    
    drawParagraph(importanceIntro);
    
    if (!m_quantitativeResult.importanceResults.isEmpty()) {
        checkPageBreak(static_cast<int>(50 * mmToPx));
        
        QList<EventImportanceResult> sortedByFv = m_quantitativeResult.importanceResults;
        std::sort(sortedByFv.begin(), sortedByFv.end(),
            [](const EventImportanceResult &a, const EventImportanceResult &b) {
                return a.fvImportanceValue > b.fvImportanceValue;
            });
        
        QList<int> colWidths;
        int col1 = static_cast<int>(15 * mmToPx);
        int col2 = static_cast<int>(35 * mmToPx);
        int col3 = static_cast<int>(25 * mmToPx);
        int col4 = static_cast<int>(25 * mmToPx);
        int col5 = static_cast<int>(25 * mmToPx);
        int col6 = static_cast<int>(20 * mmToPx);
        colWidths << col1 << col2 << col3 << col4 << col5 << col6;
        
        QStringList headerTexts;
        headerTexts << tr("排名") << tr("事件名称") << tr("FV重要度") << tr("概率重要度") << tr("关键重要度") << tr("割集数");
        drawTableRow(currentY, colWidths, headerTexts, true);
        currentY += tableRowHeight;
        
        int displayCount = qMin(12, sortedByFv.size());
        for (int i = 0; i < displayCount; ++i) {
            const EventImportanceResult &result = sortedByFv[i];
            
            if (checkPageBreak(tableRowHeight + static_cast<int>(5 * mmToPx))) {
                drawTableRow(currentY, colWidths, headerTexts, true);
                currentY += tableRowHeight;
            }
            
            QStringList rowTexts;
            rowTexts << QString::number(result.fvImportanceRank);
            rowTexts << result.eventName;
            rowTexts << formatImportanceForDisplay(result.fvImportanceValue);
            rowTexts << formatImportanceForDisplay(result.probabilityImportanceValue);
            rowTexts << formatImportanceForDisplay(result.criticalImportanceValue);
            rowTexts << QString::number(result.containingCutSetNames.size());
            
            QList<QColor> textColors;
            if (i < 3) {
                textColors << QColor(200, 0, 0);
            } else {
                textColors << QColor();
            }
            textColors << QColor() << QColor() << QColor() << QColor() << QColor();
            
            drawTableRow(currentY, colWidths, rowTexts, false, textColors);
            currentY += tableRowHeight;
        }
    }
    
    drawSectionTitle(tr("五、关键底事件分析"));
    
    if (!m_quantitativeResult.importanceResults.isEmpty()) {
        QList<EventImportanceResult> sortedByFv = m_quantitativeResult.importanceResults;
        std::sort(sortedByFv.begin(), sortedByFv.end(),
            [](const EventImportanceResult &a, const EventImportanceResult &b) {
                return a.fvImportanceValue > b.fvImportanceValue;
            });
        
        int topCount = qMin(5, sortedByFv.size());
        
        for (int i = 0; i < topCount; ++i) {
            const EventImportanceResult &result = sortedByFv[i];
            
            drawSubsectionTitle(QString(tr("第%1名: %2")).arg(i + 1).arg(result.eventName));
            
            QString detailText = QString(
                "• 底事件概率: %1\n"
                "• FV重要度: %2 (排名 #%3)\n"
                "• 概率重要度: %4 (排名 #%5)\n"
                "• 关键重要度: %6 (排名 #%7)\n"
                "• 出现在 %8 个最小割集中")
                .arg(formatProbabilityForDisplay(result.eventProbability))
                .arg(formatImportanceForDisplay(result.fvImportanceValue))
                .arg(result.fvImportanceRank)
                .arg(formatImportanceForDisplay(result.probabilityImportanceValue))
                .arg(result.probabilityImportanceRank)
                .arg(formatImportanceForDisplay(result.criticalImportanceValue))
                .arg(result.criticalImportanceRank)
                .arg(result.containingCutSetNames.size());
            
            drawParagraph(detailText, static_cast<int>(5 * mmToPx));
            
            if (result.fvImportanceValue > 0.5) {
                painter.setPen(QPen(QColor(200, 0, 0), 1));
                drawParagraph(tr("⚠ 高风险提示：该事件FV重要度超过50%，对顶事件影响显著，建议优先关注。"), 
                    static_cast<int>(5 * mmToPx));
                painter.setPen(QPen(Qt::black, 1));
            }
        }
    }
    
    drawSectionTitle(tr("六、改进建议"));
    
    QString suggestions = 
        "基于本次定量分析结果，提出以下改进建议：\n\n"
        "1. 高优先级（立即处理）：\n"
        "   • 对FV重要度排名前3的事件进行深入分析\n"
        "   • 对1阶割集中的事件考虑增加冗余设计\n"
        "   • 提高关键部件的可靠性等级\n"
        "   • 增加实时监测和报警功能\n\n"
        "2. 中优先级（短期计划）：\n"
        "   • 优化维护策略，增加关键部件检测频率\n"
        "   • 建立备件库存，确保快速更换\n"
        "   • 培训维护人员，提高故障诊断能力\n\n"
        "3. 长期优化：\n"
        "   • 基于重要度分析结果优化系统架构\n"
        "   • 考虑引入故障预测和健康管理(PHM)系统\n"
        "   • 建立持续改进机制，定期进行FTA分析\n\n"
        "4. 数据完善建议：\n"
        "   • 继续收集更多底事件的概率/失效率数据\n"
        "   • 建立设备可靠性数据库\n"
        "   • 定期更新失效数据，确保分析准确性";
    
    drawParagraph(suggestions);
    
    checkPageBreak(static_cast<int>(20 * mmToPx));
    
    currentY = pageHeight - marginY - static_cast<int>(15 * mmToPx);
    painter.setPen(QPen(QColor(150, 150, 150), 1));
    painter.setFont(smallFont);
    painter.drawText(marginX, currentY, contentWidth, lineHeight, 
        Qt::AlignCenter, 
        tr("本报告由 FTA Diagnosis Tree 系统自动生成"));
    
    painter.end();
    return true;
}