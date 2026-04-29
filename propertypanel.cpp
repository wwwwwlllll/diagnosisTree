#include "propertypanel.h"
#include <QHBoxLayout>
#include <QSpacerItem>
#include <QMessageBox>
#include <cmath>

PropertyPanel::PropertyPanel(QWidget *parent)
    : QWidget(parent)
    , m_project(nullptr)
    , m_currentEventId("")
    , m_isLoading(false)
    , m_stackedWidget(nullptr)
    , m_noSelectionPage(nullptr)
    , m_eventPropertiesPage(nullptr)
    , m_noSelectionLabel(nullptr)
    , m_basicInfoGroup(nullptr)
    , m_eventIdEdit(nullptr)
    , m_eventNameEdit(nullptr)
    , m_eventDescriptionEdit(nullptr)
    , m_eventTypeCombo(nullptr)
    , m_gateTypeCombo(nullptr)
    , m_probabilityGroup(nullptr)
    , m_probabilityInputModeCombo(nullptr)
    , m_probabilitySpin(nullptr)
    , m_probabilityUnitEdit(nullptr)
    , m_failureRateWidget(nullptr)
    , m_failureRateSpin(nullptr)
    , m_failureRateUnitCombo(nullptr)
    , m_missionTimeSpin(nullptr)
    , m_missionTimeUnitCombo(nullptr)
    , m_calculatedProbabilityLabel(nullptr)
    , m_relationsGroup(nullptr)
    , m_childEventsLabel(nullptr)
    , m_childEventsList(nullptr)
    , m_applyButton(nullptr)
    , m_resetButton(nullptr)
{
    // 创建UI界面
    createUi();
    
    // 连接信号和槽
    connectSignalsAndSlots();
    
    // 初始显示无选择页面
    m_stackedWidget->setCurrentWidget(m_noSelectionPage);
}

PropertyPanel::~PropertyPanel()
{
}

void PropertyPanel::setProject(const QSharedPointer<Project> &project)
{
    m_project = project;
    
    // 清除当前显示的事件属性
    clearEventProperties();
}

void PropertyPanel::clearProject()
{
    m_project.clear();
    clearEventProperties();
}

void PropertyPanel::showEventProperties(const QString &eventId)
{
    if (!m_project || eventId.isEmpty()) {
        clearEventProperties();
        return;
    }
    
    QSharedPointer<Event> event = m_project->event(eventId);
    if (!event) {
        clearEventProperties();
        return;
    }
    
    // 检查是否有未保存的修改
    if (hasUnsavedChanges()) {
        QMessageBox::StandardButton result = QMessageBox::question(
            this,
            tr("Unsaved Changes"),
            tr("There are unsaved changes to the current event.\n"
               "Do you want to apply these changes before switching?"),
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel,
            QMessageBox::Yes
        );
        
        if (result == QMessageBox::Cancel) {
            return;
        } else if (result == QMessageBox::Yes) {
            onApplyClicked();
        }
    }
    
    // 加载新事件的属性
    m_currentEventId = eventId;
    loadEventToUi(event);
    m_stackedWidget->setCurrentWidget(m_eventPropertiesPage);
    updateButtonStates();
}

void PropertyPanel::clearEventProperties()
{
    m_currentEventId.clear();
    m_stackedWidget->setCurrentWidget(m_noSelectionPage);
    updateButtonStates();
}

void PropertyPanel::onApplyClicked()
{
    if (!m_project || m_currentEventId.isEmpty()) {
        return;
    }
    
    QSharedPointer<Event> event = m_project->event(m_currentEventId);
    if (!event) {
        return;
    }
    
    // 保存UI值到事件
    saveUiToEvent(event);
    
    // 发出事件修改信号
    emit eventModified(m_currentEventId);
    
    // 更新按钮状态
    updateButtonStates();
}

void PropertyPanel::onResetClicked()
{
    if (!m_project || m_currentEventId.isEmpty()) {
        return;
    }
    
    QSharedPointer<Event> event = m_project->event(m_currentEventId);
    if (!event) {
        return;
    }
    
    // 重新加载事件属性
    loadEventToUi(event);
    updateButtonStates();
}

void PropertyPanel::onEventTypeChanged(int index)
{
    Q_UNUSED(index)
    
    // 更新UI控件的启用状态
    updateUiEnabledState();
    
    // 标记有修改
    onPropertyChanged();
}

void PropertyPanel::onPropertyChanged()
{
    if (m_isLoading) {
        return;
    }
    
    updateButtonStates();
}

void PropertyPanel::createUi()
{
    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    
    // 创建堆叠窗口
    m_stackedWidget = new QStackedWidget(this);
    
    // 创建各个页面
    createNoSelectionPage();
    createEventPropertiesPage();
    
    // 添加页面到堆叠窗口
    m_stackedWidget->addWidget(m_noSelectionPage);
    m_stackedWidget->addWidget(m_eventPropertiesPage);
    
    mainLayout->addWidget(m_stackedWidget);
    
    setLayout(mainLayout);
}

void PropertyPanel::createNoSelectionPage()
{
    m_noSelectionPage = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(m_noSelectionPage);
    
    // 创建提示标签
    m_noSelectionLabel = new QLabel(tr("Select an event to view its properties"));
    m_noSelectionLabel->setAlignment(Qt::AlignCenter);
    m_noSelectionLabel->setStyleSheet("color: gray; font-size: 14px;");
    
    layout->addStretch();
    layout->addWidget(m_noSelectionLabel);
    layout->addStretch();
    
    m_noSelectionPage->setLayout(layout);
}

void PropertyPanel::createEventPropertiesPage()
{
    m_eventPropertiesPage = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(m_eventPropertiesPage);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    
    // 滚动区域
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    
    QWidget *scrollContent = new QWidget();
    QVBoxLayout *scrollLayout = new QVBoxLayout(scrollContent);
    scrollLayout->setSpacing(10);
    scrollLayout->setContentsMargins(5, 5, 5, 5);
    
    // 基本信息分组
    m_basicInfoGroup = new QGroupBox(tr("Basic Information"));
    QFormLayout *basicLayout = new QFormLayout(m_basicInfoGroup);
    basicLayout->setSpacing(8);
    
    // 事件ID（只读）
    m_eventIdEdit = new QLineEdit();
    m_eventIdEdit->setReadOnly(true);
    m_eventIdEdit->setToolTip(tr("Unique identifier of the event (read-only)"));
    basicLayout->addRow(tr("Event ID:"), m_eventIdEdit);
    
    // 事件名称
    m_eventNameEdit = new QLineEdit();
    m_eventNameEdit->setPlaceholderText(tr("Enter event name"));
    basicLayout->addRow(tr("Name:"), m_eventNameEdit);
    
    // 事件描述
    m_eventDescriptionEdit = new QTextEdit();
    m_eventDescriptionEdit->setPlaceholderText(tr("Enter event description"));
    m_eventDescriptionEdit->setMaximumHeight(80);
    basicLayout->addRow(tr("Description:"), m_eventDescriptionEdit);
    
    // 事件类型
    m_eventTypeCombo = new QComboBox();
    populateEventTypeCombo();
    basicLayout->addRow(tr("Type:"), m_eventTypeCombo);
    
    // 门类型
    m_gateTypeCombo = new QComboBox();
    populateGateTypeCombo();
    basicLayout->addRow(tr("Gate Type:"), m_gateTypeCombo);
    
    scrollLayout->addWidget(m_basicInfoGroup);
    
    m_probabilityGroup = new QGroupBox(tr("Probability Information"));
    QVBoxLayout *probGroupLayout = new QVBoxLayout(m_probabilityGroup);
    probGroupLayout->setSpacing(8);
    
    QHBoxLayout *modeLayout = new QHBoxLayout();
    QLabel *modeLabel = new QLabel(tr("Input Mode:"));
    m_probabilityInputModeCombo = new QComboBox();
    m_probabilityInputModeCombo->addItem(tr("Direct Probability"), static_cast<int>(Event::ProbabilityInputMode::DirectProbability));
    m_probabilityInputModeCombo->addItem(tr("Failure Rate + Mission Time"), static_cast<int>(Event::ProbabilityInputMode::FailureRateWithTime));
    modeLayout->addWidget(modeLabel);
    modeLayout->addWidget(m_probabilityInputModeCombo);
    modeLayout->addStretch();
    probGroupLayout->addLayout(modeLayout);
    
    QWidget *directProbWidget = new QWidget();
    QFormLayout *directProbLayout = new QFormLayout(directProbWidget);
    directProbLayout->setContentsMargins(0, 0, 0, 0);
    directProbLayout->setSpacing(8);
    
    m_probabilitySpin = new QDoubleSpinBox();
    m_probabilitySpin->setRange(0.0, 1.0);
    m_probabilitySpin->setDecimals(10);
    m_probabilitySpin->setSingleStep(0.0001);
    m_probabilitySpin->setToolTip(tr("Probability value, must be between 0 and 1"));
    directProbLayout->addRow(tr("Probability:"), m_probabilitySpin);
    
    m_probabilityUnitEdit = new QLineEdit();
    m_probabilityUnitEdit->setPlaceholderText(tr("e.g., per hour, per mission"));
    directProbLayout->addRow(tr("Unit:"), m_probabilityUnitEdit);
    
    probGroupLayout->addWidget(directProbWidget);
    
    m_failureRateWidget = new QWidget();
    QFormLayout *frLayout = new QFormLayout(m_failureRateWidget);
    frLayout->setContentsMargins(0, 0, 0, 0);
    frLayout->setSpacing(8);
    
    QHBoxLayout *frInputLayout = new QHBoxLayout();
    m_failureRateSpin = new QDoubleSpinBox();
    m_failureRateSpin->setRange(0.0, 1.0);
    m_failureRateSpin->setDecimals(10);
    m_failureRateSpin->setSingleStep(0.000001);
    m_failureRateSpin->setToolTip(tr("Failure rate λ"));
    m_failureRateUnitCombo = new QComboBox();
    m_failureRateUnitCombo->addItem(tr("1/hour"), "1/hour");
    m_failureRateUnitCombo->addItem(tr("1/day"), "1/day");
    m_failureRateUnitCombo->addItem(tr("1/year"), "1/year");
    m_failureRateUnitCombo->addItem(tr("1/mission"), "1/mission");
    frInputLayout->addWidget(m_failureRateSpin, 1);
    frInputLayout->addWidget(m_failureRateUnitCombo);
    frLayout->addRow(tr("Failure Rate (λ):"), frInputLayout);
    
    QHBoxLayout *mtInputLayout = new QHBoxLayout();
    m_missionTimeSpin = new QDoubleSpinBox();
    m_missionTimeSpin->setRange(0.0, 1000000.0);
    m_missionTimeSpin->setDecimals(2);
    m_missionTimeSpin->setSingleStep(1.0);
    m_missionTimeSpin->setToolTip(tr("Mission time t"));
    m_missionTimeUnitCombo = new QComboBox();
    m_missionTimeUnitCombo->addItem(tr("hour"), "hour");
    m_missionTimeUnitCombo->addItem(tr("day"), "day");
    m_missionTimeUnitCombo->addItem(tr("year"), "year");
    m_missionTimeUnitCombo->addItem(tr("mission"), "mission");
    mtInputLayout->addWidget(m_missionTimeSpin, 1);
    mtInputLayout->addWidget(m_missionTimeUnitCombo);
    frLayout->addRow(tr("Mission Time (t):"), mtInputLayout);
    
    m_calculatedProbabilityLabel = new QLabel();
    m_calculatedProbabilityLabel->setStyleSheet("font-weight: bold; color: darkblue;");
    frLayout->addRow(tr("Calculated P=1-e^(-λt):"), m_calculatedProbabilityLabel);
    
    QLabel *formulaLabel = new QLabel(tr("Formula: P = 1 - e^(-λ × t)"));
    formulaLabel->setStyleSheet("color: gray; font-size: 11px;");
    frLayout->addRow("", formulaLabel);
    
    probGroupLayout->addWidget(m_failureRateWidget);
    
    scrollLayout->addWidget(m_probabilityGroup);
    
    // 关系信息分组
    m_relationsGroup = new QGroupBox(tr("Relations"));
    QVBoxLayout *relLayout = new QVBoxLayout(m_relationsGroup);
    relLayout->setSpacing(5);
    
    m_childEventsLabel = new QLabel(tr("Child Events:"));
    relLayout->addWidget(m_childEventsLabel);
    
    m_childEventsList = new QLabel(tr("(None)"));
    m_childEventsList->setStyleSheet("color: gray;");
    m_childEventsList->setWordWrap(true);
    relLayout->addWidget(m_childEventsList);
    
    scrollLayout->addWidget(m_relationsGroup);
    
    // 添加弹簧
    scrollLayout->addStretch();
    
    scrollArea->setWidget(scrollContent);
    mainLayout->addWidget(scrollArea, 1);
    
    // 按钮布局
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    m_applyButton = new QPushButton(tr("Apply"));
    m_applyButton->setToolTip(tr("Apply changes to the event"));
    
    m_resetButton = new QPushButton(tr("Reset"));
    m_resetButton->setToolTip(tr("Reset to original values"));
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_applyButton);
    buttonLayout->addWidget(m_resetButton);
    
    mainLayout->addLayout(buttonLayout);
    
    m_eventPropertiesPage->setLayout(mainLayout);
}

void PropertyPanel::connectSignalsAndSlots()
{
    connect(m_eventNameEdit, &QLineEdit::textChanged,
            this, &PropertyPanel::onPropertyChanged);
    connect(m_eventDescriptionEdit, &QTextEdit::textChanged,
            this, &PropertyPanel::onPropertyChanged);
    connect(m_eventTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PropertyPanel::onEventTypeChanged);
    connect(m_gateTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PropertyPanel::onPropertyChanged);
    
    connect(m_probabilityInputModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PropertyPanel::onProbabilityInputModeChanged);
    connect(m_probabilitySpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &PropertyPanel::onPropertyChanged);
    connect(m_probabilityUnitEdit, &QLineEdit::textChanged,
            this, &PropertyPanel::onPropertyChanged);
    
    connect(m_failureRateSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &PropertyPanel::onFailureRateOrTimeChanged);
    connect(m_failureRateUnitCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PropertyPanel::onPropertyChanged);
    connect(m_missionTimeSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &PropertyPanel::onFailureRateOrTimeChanged);
    connect(m_missionTimeUnitCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PropertyPanel::onPropertyChanged);
    
    connect(m_applyButton, &QPushButton::clicked,
            this, &PropertyPanel::onApplyClicked);
    connect(m_resetButton, &QPushButton::clicked,
            this, &PropertyPanel::onResetClicked);
}

void PropertyPanel::loadEventToUi(const QSharedPointer<Event> &event)
{
    if (!event) {
        return;
    }
    
    m_isLoading = true;
    
    // 基本信息
    m_eventIdEdit->setText(event->id());
    m_eventNameEdit->setText(event->name());
    m_eventDescriptionEdit->setPlainText(event->description());
    
    // 设置事件类型
    int typeIndex = -1;
    QString typeStr = Event::eventTypeToString(event->type());
    for (int i = 0; i < m_eventTypeCombo->count(); ++i) {
        if (m_eventTypeCombo->itemData(i).toString() == typeStr) {
            typeIndex = i;
            break;
        }
    }
    if (typeIndex >= 0) {
        m_eventTypeCombo->setCurrentIndex(typeIndex);
    }
    
    // 设置门类型
    int gateIndex = -1;
    QString gateStr = Event::gateTypeToString(event->gateType());
    for (int i = 0; i < m_gateTypeCombo->count(); ++i) {
        if (m_gateTypeCombo->itemData(i).toString() == gateStr) {
            gateIndex = i;
            break;
        }
    }
    if (gateIndex >= 0) {
        m_gateTypeCombo->setCurrentIndex(gateIndex);
    }
    
    int modeIndex = m_probabilityInputModeCombo->findData(
        static_cast<int>(event->probabilityInputMode()));
    if (modeIndex >= 0) {
        m_probabilityInputModeCombo->setCurrentIndex(modeIndex);
    }
    
    m_probabilitySpin->setValue(event->probability());
    m_probabilityUnitEdit->setText(event->probabilityUnit());
    
    m_failureRateSpin->setValue(event->failureRate());
    int frUnitIndex = m_failureRateUnitCombo->findData(event->failureRateUnit());
    if (frUnitIndex >= 0) {
        m_failureRateUnitCombo->setCurrentIndex(frUnitIndex);
    }
    
    m_missionTimeSpin->setValue(event->missionTime());
    int mtUnitIndex = m_missionTimeUnitCombo->findData(event->missionTimeUnit());
    if (mtUnitIndex >= 0) {
        m_missionTimeUnitCombo->setCurrentIndex(mtUnitIndex);
    }
    
    updateCalculatedProbability();
    
    // 子事件列表
    QList<QString> childIds = event->childEventIds();
    if (childIds.isEmpty()) {
        m_childEventsList->setText(tr("(None)"));
        m_childEventsList->setStyleSheet("color: gray;");
    } else {
        QStringList childNames;
        if (m_project) {
            for (const QString &childId : childIds) {
                QSharedPointer<Event> childEvent = m_project->event(childId);
                if (childEvent) {
                    childNames.append(childEvent->name());
                } else {
                    childNames.append(childId);
                }
            }
        }
        m_childEventsList->setText(childNames.join(", "));
        m_childEventsList->setStyleSheet("");
    }
    
    // 更新UI启用状态
    updateUiEnabledState();
    
    m_isLoading = false;
}

void PropertyPanel::saveUiToEvent(const QSharedPointer<Event> &event)
{
    if (!event) {
        return;
    }
    
    event->setName(m_eventNameEdit->text().trimmed());
    event->setDescription(m_eventDescriptionEdit->toPlainText().trimmed());
    
    if (m_eventTypeCombo->currentIndex() >= 0) {
        QString typeStr = m_eventTypeCombo->currentData().toString();
        event->setType(Event::stringToEventType(typeStr));
    }
    
    if (m_gateTypeCombo->currentIndex() >= 0) {
        QString gateStr = m_gateTypeCombo->currentData().toString();
        event->setGateType(Event::stringToGateType(gateStr));
    }
    
    if (m_probabilityInputModeCombo->currentIndex() >= 0) {
        int modeData = m_probabilityInputModeCombo->currentData().toInt();
        event->setProbabilityInputMode(static_cast<Event::ProbabilityInputMode>(modeData));
    }
    
    event->setProbability(m_probabilitySpin->value());
    event->setProbabilityUnit(m_probabilityUnitEdit->text().trimmed());
    
    event->setFailureRate(m_failureRateSpin->value());
    event->setFailureRateUnit(m_failureRateUnitCombo->currentData().toString());
    
    event->setMissionTime(m_missionTimeSpin->value());
    event->setMissionTimeUnit(m_missionTimeUnitCombo->currentData().toString());
}

void PropertyPanel::updateUiEnabledState()
{
    if (m_eventTypeCombo->currentIndex() < 0) {
        return;
    }
    
    QString typeStr = m_eventTypeCombo->currentData().toString();
    EventType type = Event::stringToEventType(typeStr);
    
    bool gateEnabled = (type == EventType::TopEvent || type == EventType::IntermediateEvent);
    m_gateTypeCombo->setEnabled(gateEnabled);
    
    updateProbabilityInputModeDisplay();
}

void PropertyPanel::updateProbabilityInputModeDisplay()
{
    if (m_isLoading || !m_probabilityInputModeCombo) {
        return;
    }
    
    if (m_probabilityInputModeCombo->currentIndex() < 0) {
        return;
    }
    
    int modeData = m_probabilityInputModeCombo->currentData().toInt();
    Event::ProbabilityInputMode mode = static_cast<Event::ProbabilityInputMode>(modeData);
    
    QWidget *directProbWidget = nullptr;
    if (m_probabilityGroup && m_probabilityGroup->layout()) {
        QLayoutItem *item = m_probabilityGroup->layout()->itemAt(1);
        if (item && item->widget()) {
            directProbWidget = item->widget();
        }
    }
    
    if (mode == Event::ProbabilityInputMode::DirectProbability) {
        if (directProbWidget) directProbWidget->setVisible(true);
        if (m_failureRateWidget) m_failureRateWidget->setVisible(false);
    } else {
        if (directProbWidget) directProbWidget->setVisible(false);
        if (m_failureRateWidget) m_failureRateWidget->setVisible(true);
    }
}

void PropertyPanel::updateCalculatedProbability()
{
    if (!m_failureRateSpin || !m_missionTimeSpin || !m_calculatedProbabilityLabel) {
        return;
    }
    
    double lambda = m_failureRateSpin->value();
    double t = m_missionTimeSpin->value();
    
    if (lambda <= 0.0 || t <= 0.0) {
        m_calculatedProbabilityLabel->setText(tr("Invalid: λ and t must be > 0"));
        return;
    }
    
    double lambda_t = lambda * t;
    double calculatedProb;
    
    if (lambda_t > 700.0) {
        calculatedProb = 1.0;
    } else {
        calculatedProb = 1.0 - std::exp(-lambda_t);
    }
    
    QString probText;
    if (calculatedProb == 1.0) {
        probText = "1.0 (λt too large)";
    } else if (calculatedProb < 0.0001 || calculatedProb > 0.9999) {
        probText = QString::number(calculatedProb, 'e', 6);
    } else {
        probText = QString::number(calculatedProb, 'f', 8);
    }
    
    m_calculatedProbabilityLabel->setText(probText);
}

void PropertyPanel::onProbabilityInputModeChanged(int index)
{
    Q_UNUSED(index)
    if (m_isLoading) {
        return;
    }
    
    updateProbabilityInputModeDisplay();
    onPropertyChanged();
}

void PropertyPanel::onFailureRateOrTimeChanged()
{
    if (m_isLoading) {
        return;
    }
    
    updateCalculatedProbability();
    onPropertyChanged();
}

bool PropertyPanel::hasUnsavedChanges() const
{
    if (!m_project || m_currentEventId.isEmpty()) {
        return false;
    }
    
    QSharedPointer<Event> event = m_project->event(m_currentEventId);
    if (!event) {
        return false;
    }
    
    // 比较名称
    if (m_eventNameEdit->text().trimmed() != event->name()) {
        return true;
    }
    
    // 比较描述
    if (m_eventDescriptionEdit->toPlainText().trimmed() != event->description()) {
        return true;
    }
    
    // 比较事件类型
    if (m_eventTypeCombo->currentIndex() >= 0) {
        QString typeStr = m_eventTypeCombo->currentData().toString();
        if (typeStr != Event::eventTypeToString(event->type())) {
            return true;
        }
    }
    
    // 比较门类型
    if (m_gateTypeCombo->currentIndex() >= 0) {
        QString gateStr = m_gateTypeCombo->currentData().toString();
        if (gateStr != Event::gateTypeToString(event->gateType())) {
            return true;
        }
    }
    
    if (m_probabilitySpin->value() != event->probability()) {
        return true;
    }
    
    if (m_probabilityUnitEdit->text().trimmed() != event->probabilityUnit()) {
        return true;
    }
    
    if (m_probabilityInputModeCombo->currentIndex() >= 0) {
        int modeData = m_probabilityInputModeCombo->currentData().toInt();
        Event::ProbabilityInputMode currentMode = static_cast<Event::ProbabilityInputMode>(modeData);
        if (currentMode != event->probabilityInputMode()) {
            return true;
        }
    }
    
    if (m_failureRateSpin->value() != event->failureRate()) {
        return true;
    }
    
    if (m_failureRateUnitCombo->currentData().toString() != event->failureRateUnit()) {
        return true;
    }
    
    if (m_missionTimeSpin->value() != event->missionTime()) {
        return true;
    }
    
    if (m_missionTimeUnitCombo->currentData().toString() != event->missionTimeUnit()) {
        return true;
    }
    
    return false;
}

void PropertyPanel::populateEventTypeCombo()
{
    m_eventTypeCombo->clear();
    
    // 添加所有事件类型
    m_eventTypeCombo->addItem(tr("Top Event"), "TopEvent");
    m_eventTypeCombo->addItem(tr("Intermediate Event"), "IntermediateEvent");
    m_eventTypeCombo->addItem(tr("Basic Event"), "BasicEvent");
    m_eventTypeCombo->addItem(tr("Undeveloped Event"), "UndevelopedEvent");
    m_eventTypeCombo->addItem(tr("Conditioning Event"), "ConditioningEvent");
    m_eventTypeCombo->addItem(tr("In Event"), "InEvent");
    m_eventTypeCombo->addItem(tr("Out Event"), "OutEvent");
}

void PropertyPanel::populateGateTypeCombo()
{
    m_gateTypeCombo->clear();
    
    // 添加所有门类型
    m_gateTypeCombo->addItem(tr("AND Gate"), "AND");
    m_gateTypeCombo->addItem(tr("OR Gate"), "OR");
    m_gateTypeCombo->addItem(tr("NOT Gate"), "NOT");
    m_gateTypeCombo->addItem(tr("XOR Gate"), "XOR");
    m_gateTypeCombo->addItem(tr("NAND Gate"), "NAND");
    m_gateTypeCombo->addItem(tr("NOR Gate"), "NOR");
    m_gateTypeCombo->addItem(tr("Priority AND Gate"), "PriorityAND");
    m_gateTypeCombo->addItem(tr("Inhibit Gate"), "Inhibit");
    m_gateTypeCombo->addItem(tr("Sequence Enforcing Gate"), "SequenceEnforcing");
}

void PropertyPanel::updateButtonStates()
{
    bool hasChanges = hasUnsavedChanges();
    
    m_applyButton->setEnabled(hasChanges);
    m_resetButton->setEnabled(hasChanges);
}