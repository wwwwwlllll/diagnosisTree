#include "eventpanel.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QIcon>
#include <QApplication>

EventPanel::EventPanel(QWidget *parent)
    : QWidget(parent)
    , m_project(nullptr)
    , m_eventTree(nullptr)
    , m_addButton(nullptr)
    , m_deleteButton(nullptr)
    , m_editButton(nullptr)
    , m_topEventItem(nullptr)
    , m_intermediateItem(nullptr)
    , m_basicItem(nullptr)
    , m_undevelopedItem(nullptr)
    , m_otherItem(nullptr)
    , m_contextMenu(nullptr)
    , m_addEventMenu(nullptr)
    , m_addTopEventAction(nullptr)
    , m_addIntermediateEventAction(nullptr)
    , m_addBasicEventAction(nullptr)
    , m_addUndevelopedEventAction(nullptr)
    , m_deleteEventAction(nullptr)
    , m_editEventAction(nullptr)
{
    // 创建UI界面
    createUi();
    
    // 创建右键菜单
    createContextMenu();
    
    // 连接信号和槽
    connectSignalsAndSlots();
    
    // 更新按钮状态
    updateButtonStates();
}

EventPanel::~EventPanel()
{
}

void EventPanel::setProject(const QSharedPointer<Project> &project)
{
    m_project = project;
    refreshEvents();
    updateButtonStates();
}

void EventPanel::clearProject()
{
    m_project.clear();
    m_eventTree->clear();
    createTreeWidget();
    updateButtonStates();
}

void EventPanel::refreshEvents()
{
    if (!m_project) {
        return;
    }
    
    // 清空树形视图
    m_eventTree->clear();
    
    // 重新创建分类项
    createTreeWidget();
    
    // 添加所有事件
    QMap<QString, QSharedPointer<Event>> events = m_project->events();
    QMapIterator<QString, QSharedPointer<Event>> it(events);
    while (it.hasNext()) {
        it.next();
        addEventToTree(it.value());
    }
    
    // 展开所有分类项
    m_eventTree->expandAll();
}

void EventPanel::onItemClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column)
    
    if (!item) {
        return;
    }
    
    // 检查是否是分类项
    QString eventId = item->data(0, Qt::UserRole).toString();
    if (!eventId.isEmpty()) {
        emit eventSelected(eventId);
    }
}

void EventPanel::onItemDoubleClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column)
    
    if (!item) {
        return;
    }
    
    QString eventId = item->data(0, Qt::UserRole).toString();
    if (!eventId.isEmpty()) {
        emit editEventRequested(eventId);
    }
}

void EventPanel::onAddEventClicked()
{
    // 显示添加事件子菜单
    if (m_addEventMenu) {
        QPoint pos = m_addButton->mapToGlobal(QPoint(0, m_addButton->height()));
        m_addEventMenu->exec(pos);
    }
}

void EventPanel::onDeleteEventClicked()
{
    QString eventId = getSelectedEventId();
    if (eventId.isEmpty()) {
        return;
    }
    
    // 确认删除
    QMessageBox::StandardButton result = QMessageBox::question(
        this,
        tr("Delete Event"),
        tr("Are you sure you want to delete this event?\n\n"
           "Note: This will also remove all references to this event in other events."),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );
    
    if (result == QMessageBox::Yes) {
        emit deleteEventRequested(eventId);
    }
}

void EventPanel::onEditEventClicked()
{
    QString eventId = getSelectedEventId();
    if (!eventId.isEmpty()) {
        emit editEventRequested(eventId);
    }
}

void EventPanel::onAddTopEvent()
{
    emit addEventRequested(EventType::TopEvent);
}

void EventPanel::onAddIntermediateEvent()
{
    emit addEventRequested(EventType::IntermediateEvent);
}

void EventPanel::onAddBasicEvent()
{
    emit addEventRequested(EventType::BasicEvent);
}

void EventPanel::onAddUndevelopedEvent()
{
    emit addEventRequested(EventType::UndevelopedEvent);
}

void EventPanel::onSelectionChanged()
{
    updateButtonStates();
}

void EventPanel::contextMenuEvent(QContextMenuEvent *event)
{
    if (!m_project) {
        return;
    }
    
    // 检查点击的位置是否在项目上
    QTreeWidgetItem *item = m_eventTree->itemAt(event->pos());
    if (item) {
        QString eventId = item->data(0, Qt::UserRole).toString();
        if (!eventId.isEmpty()) {
            // 选中了事件项，显示编辑/删除菜单
            m_deleteEventAction->setEnabled(true);
            m_editEventAction->setEnabled(true);
        } else {
            // 选中了分类项
            m_deleteEventAction->setEnabled(false);
            m_editEventAction->setEnabled(false);
        }
    } else {
        m_deleteEventAction->setEnabled(false);
        m_editEventAction->setEnabled(false);
    }
    
    m_contextMenu->exec(event->globalPos());
}

void EventPanel::createUi()
{
    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(5);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    
    // 创建树形视图
    createTreeWidget();
    mainLayout->addWidget(m_eventTree, 1);
    
    // 创建按钮布局
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(5);
    
    createButtons();
    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();
    
    mainLayout->addLayout(buttonLayout);
    
    setLayout(mainLayout);
}

void EventPanel::createTreeWidget()
{
    if (!m_eventTree) {
        m_eventTree = new QTreeWidget(this);
        m_eventTree->setHeaderLabels(QStringList() << tr("Events"));
        m_eventTree->setRootIsDecorated(true);
        m_eventTree->setItemsExpandable(true);
        m_eventTree->setSelectionMode(QAbstractItemView::SingleSelection);
        m_eventTree->header()->setSectionResizeMode(QHeaderView::Stretch);
        m_eventTree->setContextMenuPolicy(Qt::CustomContextMenu);
    }
    
    // 创建分类项
    m_topEventItem = new QTreeWidgetItem(m_eventTree);
    m_topEventItem->setText(0, tr("Top Events"));
    m_topEventItem->setIcon(0, QApplication::style()->standardIcon(QStyle::SP_ComputerIcon));
    m_topEventItem->setExpanded(true);
    
    m_intermediateItem = new QTreeWidgetItem(m_eventTree);
    m_intermediateItem->setText(0, tr("Intermediate Events"));
    m_intermediateItem->setIcon(0, QApplication::style()->standardIcon(QStyle::SP_DirIcon));
    m_intermediateItem->setExpanded(true);
    
    m_basicItem = new QTreeWidgetItem(m_eventTree);
    m_basicItem->setText(0, tr("Basic Events"));
    m_basicItem->setIcon(0, QApplication::style()->standardIcon(QStyle::SP_FileIcon));
    m_basicItem->setExpanded(true);
    
    m_undevelopedItem = new QTreeWidgetItem(m_eventTree);
    m_undevelopedItem->setText(0, tr("Undeveloped Events"));
    m_undevelopedItem->setIcon(0, QApplication::style()->standardIcon(QStyle::SP_FileDialogListView));
    m_undevelopedItem->setExpanded(true);
    
    m_otherItem = new QTreeWidgetItem(m_eventTree);
    m_otherItem->setText(0, tr("Other Events"));
    m_otherItem->setIcon(0, QApplication::style()->standardIcon(QStyle::SP_FileDialogInfoView));
    m_otherItem->setExpanded(true);
}

void EventPanel::createButtons()
{
    m_addButton = new QPushButton(tr("Add"), this);
    m_addButton->setToolTip(tr("Add new event"));
    
    m_editButton = new QPushButton(tr("Edit"), this);
    m_editButton->setToolTip(tr("Edit selected event"));
    
    m_deleteButton = new QPushButton(tr("Delete"), this);
    m_deleteButton->setToolTip(tr("Delete selected event"));
}

void EventPanel::createContextMenu()
{
    m_contextMenu = new QMenu(this);
    
    // 添加事件子菜单
    m_addEventMenu = m_contextMenu->addMenu(tr("Add Event"));
    
    m_addTopEventAction = m_addEventMenu->addAction(tr("Top Event"));
    m_addIntermediateEventAction = m_addEventMenu->addAction(tr("Intermediate Event"));
    m_addBasicEventAction = m_addEventMenu->addAction(tr("Basic Event"));
    m_addUndevelopedEventAction = m_addEventMenu->addAction(tr("Undeveloped Event"));
    
    m_contextMenu->addSeparator();
    
    m_editEventAction = m_contextMenu->addAction(tr("Edit Event"));
    m_deleteEventAction = m_contextMenu->addAction(tr("Delete Event"));
}

void EventPanel::connectSignalsAndSlots()
{
    // 树形视图信号
    connect(m_eventTree, &QTreeWidget::itemClicked,
            this, &EventPanel::onItemClicked);
    connect(m_eventTree, &QTreeWidget::itemDoubleClicked,
            this, &EventPanel::onItemDoubleClicked);
    connect(m_eventTree->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, &EventPanel::onSelectionChanged);
    
    // 按钮信号
    connect(m_addButton, &QPushButton::clicked,
            this, &EventPanel::onAddEventClicked);
    connect(m_editButton, &QPushButton::clicked,
            this, &EventPanel::onEditEventClicked);
    connect(m_deleteButton, &QPushButton::clicked,
            this, &EventPanel::onDeleteEventClicked);
    
    // 右键菜单信号
    connect(m_addTopEventAction, &QAction::triggered,
            this, &EventPanel::onAddTopEvent);
    connect(m_addIntermediateEventAction, &QAction::triggered,
            this, &EventPanel::onAddIntermediateEvent);
    connect(m_addBasicEventAction, &QAction::triggered,
            this, &EventPanel::onAddBasicEvent);
    connect(m_addUndevelopedEventAction, &QAction::triggered,
            this, &EventPanel::onAddUndevelopedEvent);
    connect(m_editEventAction, &QAction::triggered,
            this, &EventPanel::onEditEventClicked);
    connect(m_deleteEventAction, &QAction::triggered,
            this, &EventPanel::onDeleteEventClicked);
}

void EventPanel::addEventToTree(const QSharedPointer<Event> &event)
{
    if (!event) {
        return;
    }
    
    // 获取对应分类的父项
    QTreeWidgetItem *parentItem = getParentItemForType(event->type());
    if (!parentItem) {
        return;
    }
    
    // 创建新的树形项
    QTreeWidgetItem *item = new QTreeWidgetItem(parentItem);
    item->setText(0, event->name());
    item->setData(0, Qt::UserRole, event->id());
    item->setToolTip(0, event->description());
    
    // 设置图标
    switch (event->type()) {
        case EventType::TopEvent:
            item->setIcon(0, QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
            break;
        case EventType::IntermediateEvent:
            item->setIcon(0, QApplication::style()->standardIcon(QStyle::SP_ArrowForward));
            break;
        case EventType::BasicEvent:
            item->setIcon(0, QApplication::style()->standardIcon(QStyle::SP_DialogYesButton));
            break;
        case EventType::UndevelopedEvent:
            item->setIcon(0, QApplication::style()->standardIcon(QStyle::SP_FileDialogContentsView));
            break;
        default:
            item->setIcon(0, QApplication::style()->standardIcon(QStyle::SP_FileIcon));
            break;
    }
}

QTreeWidgetItem* EventPanel::getParentItemForType(EventType type)
{
    switch (type) {
        case EventType::TopEvent:
            return m_topEventItem;
        case EventType::IntermediateEvent:
            return m_intermediateItem;
        case EventType::BasicEvent:
            return m_basicItem;
        case EventType::UndevelopedEvent:
            return m_undevelopedItem;
        default:
            return m_otherItem;
    }
}

QString EventPanel::getEventTypeName(EventType type) const
{
    switch (type) {
        case EventType::TopEvent: return tr("Top Event");
        case EventType::IntermediateEvent: return tr("Intermediate Event");
        case EventType::BasicEvent: return tr("Basic Event");
        case EventType::UndevelopedEvent: return tr("Undeveloped Event");
        case EventType::ConditioningEvent: return tr("Conditioning Event");
        case EventType::InEvent: return tr("In Event");
        case EventType::OutEvent: return tr("Out Event");
        default: return tr("Unknown");
    }
}

QString EventPanel::getEventTypeIcon(EventType type) const
{
    Q_UNUSED(type)
    return QString();
}

void EventPanel::updateButtonStates()
{
    bool hasProject = !m_project.isNull();
    bool hasSelection = !getSelectedEventId().isEmpty();
    
    m_addButton->setEnabled(hasProject);
    m_editButton->setEnabled(hasProject && hasSelection);
    m_deleteButton->setEnabled(hasProject && hasSelection);
}

QString EventPanel::getSelectedEventId() const
{
    QList<QTreeWidgetItem*> selectedItems = m_eventTree->selectedItems();
    if (selectedItems.isEmpty()) {
        return QString();
    }
    
    QTreeWidgetItem *item = selectedItems.first();
    return item->data(0, Qt::UserRole).toString();
}