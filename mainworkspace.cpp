#include "mainworkspace.h"
#include <QApplication>
#include <QIcon>
#include <QStyle>
#include <QMessageBox>
#include <QUuid>

MainWorkspace::MainWorkspace(QWidget *parent)
    : QWidget(parent)
    , m_project(nullptr)
    , m_mainLayout(nullptr)
    , m_toolBar(nullptr)
    , m_horizontalSplitter(nullptr)
    , m_eventPanel(nullptr)
    , m_propertyPanel(nullptr)
    , m_graphicsScene(nullptr)
    , m_graphicsView(nullptr)
    , m_zoomInAction(nullptr)
    , m_zoomOutAction(nullptr)
    , m_fitToViewAction(nullptr)
    , m_resetZoomAction(nullptr)
    , m_addTopEventAction(nullptr)
    , m_addIntermediateEventAction(nullptr)
    , m_addBasicEventAction(nullptr)
    , m_addUndevelopedEventAction(nullptr)
    , m_deleteSelectedAction(nullptr)
    , m_isSelecting(false)
{
    // 创建UI界面
    createUi();
    
    // 连接信号和槽
    connectSignalsAndSlots();
}

MainWorkspace::~MainWorkspace()
{
}

void MainWorkspace::setProject(const QSharedPointer<Project> &project)
{
    m_project = project;
    
    // 设置各个组件的项目
    m_eventPanel->setProject(project);
    m_propertyPanel->setProject(project);
    m_graphicsScene->setProject(project);
}

void MainWorkspace::clearProject()
{
    m_project.clear();
    
    // 清除各个组件
    m_eventPanel->clearProject();
    m_propertyPanel->clearProject();
    m_graphicsScene->clearProject();
}

void MainWorkspace::refreshAll()
{
    if (m_eventPanel) {
        m_eventPanel->refreshEvents();
    }
    
    if (m_graphicsScene) {
        m_graphicsScene->refreshScene();
    }
}

void MainWorkspace::onEventPanelEventSelected(const QString &eventId)
{
    if (m_isSelecting) {
        return;
    }
    
    m_isSelecting = true;
    
    // 在图形场景中选择对应的事件
    if (m_graphicsScene) {
        // 清除当前选择
        m_graphicsScene->clearSelection();
        
        // 选择指定事件
        EventGraphicsItem *item = m_graphicsScene->eventItem(eventId);
        if (item) {
            item->setSelected(true);
            
            // 确保该项可见
            // m_graphicsView->ensureVisible(item);
        }
    }
    
    // 在属性面板中显示属性
    if (m_propertyPanel) {
        m_propertyPanel->showEventProperties(eventId);
    }
    
    m_isSelecting = false;
}

void MainWorkspace::onEventPanelAddEventRequested(EventType type)
{
    addNewEvent(type);
}

void MainWorkspace::onEventPanelDeleteEventRequested(const QString &eventId)
{
    deleteEvent(eventId);
}

void MainWorkspace::onEventPanelEditEventRequested(const QString &eventId)
{
    // 编辑事件 - 目前通过属性面板实现
    if (m_propertyPanel) {
        m_propertyPanel->showEventProperties(eventId);
    }
}

void MainWorkspace::onSceneEventSelected(const QString &eventId)
{
    if (m_isSelecting) {
        return;
    }
    
    m_isSelecting = true;
    
    // 在事件面板中选择对应的事件
    // 注意：事件面板目前不支持程序化选择，但可以通过刷新来同步
    if (m_eventPanel) {
        // 刷新事件面板以同步（如果需要）
    }
    
    // 在属性面板中显示属性
    if (m_propertyPanel) {
        m_propertyPanel->showEventProperties(eventId);
    }
    
    m_isSelecting = false;
}

void MainWorkspace::onSceneEventDoubleClicked(const QString &eventId)
{
    // 双击编辑事件
    if (m_propertyPanel) {
        m_propertyPanel->showEventProperties(eventId);
    }
}

void MainWorkspace::onSceneAddEventRequested(const QPointF &position)
{
    // 这里简化处理，默认添加基本事件
    // 实际实现应该根据用户选择的类型添加
    addNewEvent(EventType::BasicEvent, position);
}

void MainWorkspace::onSceneDeleteEventRequested(const QString &eventId)
{
    deleteEvent(eventId);
}

void MainWorkspace::onSceneEditEventRequested(const QString &eventId)
{
    if (m_propertyPanel) {
        m_propertyPanel->showEventProperties(eventId);
    }
}

void MainWorkspace::onSceneConnectionCreated(const QString &parentId, const QString &childId)
{
    if (!m_project) {
        return;
    }
    
    // 获取父事件
    QSharedPointer<Event> parentEvent = m_project->event(parentId);
    if (!parentEvent) {
        return;
    }
    
    // 检查是否已存在此连接
    if (parentEvent->childEventIds().contains(childId)) {
        return;
    }
    
    // 添加子事件ID
    parentEvent->addChildEventId(childId);
    
    // 刷新场景以显示新连接
    m_graphicsScene->refreshScene();
    
    // 发出修改信号
    emit workspaceModified();
}

void MainWorkspace::onSceneModified()
{
    emit workspaceModified();
}

void MainWorkspace::onPropertyPanelEventModified(const QString &eventId)
{
    // 事件属性已修改，更新显示
    updateEventDisplay(eventId);
    
    // 发出修改信号
    emit workspaceModified();
}

void MainWorkspace::onZoomInClicked()
{
    if (m_graphicsView) {
        m_graphicsView->zoomIn();
    }
}

void MainWorkspace::onZoomOutClicked()
{
    if (m_graphicsView) {
        m_graphicsView->zoomOut();
    }
}

void MainWorkspace::onFitToViewClicked()
{
    if (m_graphicsView) {
        m_graphicsView->fitToView();
    }
}

void MainWorkspace::onResetZoomClicked()
{
    if (m_graphicsView) {
        m_graphicsView->resetZoom();
    }
}

void MainWorkspace::onAddTopEventClicked()
{
    addNewEvent(EventType::TopEvent);
}

void MainWorkspace::onAddIntermediateEventClicked()
{
    addNewEvent(EventType::IntermediateEvent);
}

void MainWorkspace::onAddBasicEventClicked()
{
    addNewEvent(EventType::BasicEvent);
}

void MainWorkspace::onAddUndevelopedEventClicked()
{
    addNewEvent(EventType::UndevelopedEvent);
}

void MainWorkspace::onDeleteSelectedClicked()
{
    if (m_graphicsScene) {
        QString selectedId = m_graphicsScene->selectedEventId();
        if (!selectedId.isEmpty()) {
            deleteEvent(selectedId);
        }
    }
}

void MainWorkspace::createUi()
{
    // 主布局
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setSpacing(0);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    
    // 创建工具栏
    createToolBar();
    m_mainLayout->addWidget(m_toolBar);
    
    // 创建水平分割器（左-中-右）
    m_horizontalSplitter = new QSplitter(Qt::Horizontal, this);
    m_horizontalSplitter->setChildrenCollapsible(false);
    
    // 创建事件面板（左侧）
    m_eventPanel = new EventPanel(this);
    m_horizontalSplitter->addWidget(m_eventPanel);
    
    // 创建中央区域（图形视图）
    QWidget *centerWidget = new QWidget(this);
    QVBoxLayout *centerLayout = new QVBoxLayout(centerWidget);
    centerLayout->setSpacing(0);
    centerLayout->setContentsMargins(0, 0, 0, 0);
    
    // 创建图形场景和视图
    m_graphicsScene = new FTAGraphicsScene(this);
    m_graphicsView = new FTAGraphicsView(this);
    m_graphicsView->setFTAScene(m_graphicsScene);
    
    centerLayout->addWidget(m_graphicsView);
    m_horizontalSplitter->addWidget(centerWidget);
    
    // 创建属性面板（右侧）
    m_propertyPanel = new PropertyPanel(this);
    m_horizontalSplitter->addWidget(m_propertyPanel);
    
    // 设置分割器比例
    QList<int> sizes;
    sizes << 200 << 600 << 250;
    m_horizontalSplitter->setSizes(sizes);
    
    m_mainLayout->addWidget(m_horizontalSplitter, 1);
    
    setLayout(m_mainLayout);
}

void MainWorkspace::createToolBar()
{
    m_toolBar = new QToolBar(tr("Main Toolbar"), this);
    m_toolBar->setMovable(false);
    m_toolBar->setIconSize(QSize(24, 24));
    
    // 缩放相关动作
    m_zoomInAction = m_toolBar->addAction(tr("Zoom In"));
    m_zoomInAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_ArrowUp));
    m_zoomInAction->setToolTip(tr("Zoom In (Ctrl++)"));
    
    m_zoomOutAction = m_toolBar->addAction(tr("Zoom Out"));
    m_zoomOutAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_ArrowDown));
    m_zoomOutAction->setToolTip(tr("Zoom Out (Ctrl+-)"));
    
    m_fitToViewAction = m_toolBar->addAction(tr("Fit to View"));
    m_fitToViewAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_FileDialogContentsView));
    m_fitToViewAction->setToolTip(tr("Fit to View (F)"));
    
    m_resetZoomAction = m_toolBar->addAction(tr("Reset Zoom"));
    m_resetZoomAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_BrowserReload));
    m_resetZoomAction->setToolTip(tr("Reset Zoom (Ctrl+0)"));
    
    m_toolBar->addSeparator();
    
    // 添加事件动作
    m_addTopEventAction = m_toolBar->addAction(tr("Add Top Event"));
    m_addTopEventAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_MediaPlay));
    m_addTopEventAction->setToolTip(tr("Add Top Event"));
    
    m_addIntermediateEventAction = m_toolBar->addAction(tr("Add Intermediate Event"));
    m_addIntermediateEventAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_ArrowForward));
    m_addIntermediateEventAction->setToolTip(tr("Add Intermediate Event"));
    
    m_addBasicEventAction = m_toolBar->addAction(tr("Add Basic Event"));
    m_addBasicEventAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_DialogYesButton));
    m_addBasicEventAction->setToolTip(tr("Add Basic Event"));
    
    m_addUndevelopedEventAction = m_toolBar->addAction(tr("Add Undeveloped Event"));
    m_addUndevelopedEventAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_FileDialogInfoView));
    m_addUndevelopedEventAction->setToolTip(tr("Add Undeveloped Event"));
    
    m_toolBar->addSeparator();
    
    // 删除动作
    m_deleteSelectedAction = m_toolBar->addAction(tr("Delete Selected"));
    m_deleteSelectedAction->setIcon(QApplication::style()->standardIcon(QStyle::SP_TrashIcon));
    m_deleteSelectedAction->setToolTip(tr("Delete Selected Event"));
}

void MainWorkspace::connectSignalsAndSlots()
{
    // 事件面板信号
    connect(m_eventPanel, &EventPanel::eventSelected,
            this, &MainWorkspace::onEventPanelEventSelected);
    connect(m_eventPanel, &EventPanel::addEventRequested,
            this, &MainWorkspace::onEventPanelAddEventRequested);
    connect(m_eventPanel, &EventPanel::deleteEventRequested,
            this, &MainWorkspace::onEventPanelDeleteEventRequested);
    connect(m_eventPanel, &EventPanel::editEventRequested,
            this, &MainWorkspace::onEventPanelEditEventRequested);
    
    // 图形场景信号
    connect(m_graphicsScene, &FTAGraphicsScene::eventSelected,
            this, &MainWorkspace::onSceneEventSelected);
    connect(m_graphicsScene, &FTAGraphicsScene::eventDoubleClicked,
            this, &MainWorkspace::onSceneEventDoubleClicked);
    connect(m_graphicsScene, &FTAGraphicsScene::addEventRequested,
            this, &MainWorkspace::onSceneAddEventRequested);
    connect(m_graphicsScene, &FTAGraphicsScene::deleteEventRequested,
            this, &MainWorkspace::onSceneDeleteEventRequested);
    connect(m_graphicsScene, &FTAGraphicsScene::editEventRequested,
            this, &MainWorkspace::onSceneEditEventRequested);
    connect(m_graphicsScene, &FTAGraphicsScene::connectionCreated,
            this, &MainWorkspace::onSceneConnectionCreated);
    connect(m_graphicsScene, &FTAGraphicsScene::sceneModified,
            this, &MainWorkspace::onSceneModified);
    
    // 属性面板信号
    connect(m_propertyPanel, &PropertyPanel::eventModified,
            this, &MainWorkspace::onPropertyPanelEventModified);
    
    // 工具栏信号
    connect(m_zoomInAction, &QAction::triggered,
            this, &MainWorkspace::onZoomInClicked);
    connect(m_zoomOutAction, &QAction::triggered,
            this, &MainWorkspace::onZoomOutClicked);
    connect(m_fitToViewAction, &QAction::triggered,
            this, &MainWorkspace::onFitToViewClicked);
    connect(m_resetZoomAction, &QAction::triggered,
            this, &MainWorkspace::onResetZoomClicked);
    connect(m_addTopEventAction, &QAction::triggered,
            this, &MainWorkspace::onAddTopEventClicked);
    connect(m_addIntermediateEventAction, &QAction::triggered,
            this, &MainWorkspace::onAddIntermediateEventClicked);
    connect(m_addBasicEventAction, &QAction::triggered,
            this, &MainWorkspace::onAddBasicEventClicked);
    connect(m_addUndevelopedEventAction, &QAction::triggered,
            this, &MainWorkspace::onAddUndevelopedEventClicked);
    connect(m_deleteSelectedAction, &QAction::triggered,
            this, &MainWorkspace::onDeleteSelectedClicked);
}

QString MainWorkspace::addNewEvent(EventType type, const QPointF &position)
{
    if (!m_project) {
        return QString();
    }
    
    // 创建新事件
    QSharedPointer<Event> newEvent = QSharedPointer<Event>(new Event());
    
    // 设置事件ID
    newEvent->setId(generateEventId());
    
    // 设置事件名称
    QString baseName;
    switch (type) {
        case EventType::TopEvent:
            baseName = tr("Top Event");
            break;
        case EventType::IntermediateEvent:
            baseName = tr("Intermediate Event");
            break;
        case EventType::BasicEvent:
            baseName = tr("Basic Event");
            break;
        case EventType::UndevelopedEvent:
            baseName = tr("Undeveloped Event");
            break;
        default:
            baseName = tr("Event");
            break;
    }
    newEvent->setName(generateUniqueEventName(baseName));
    
    // 设置事件类型
    newEvent->setType(type);
    
    // 设置位置
    if (!position.isNull()) {
        newEvent->setPositionX(position.x());
        newEvent->setPositionY(position.y());
    } else {
        // 默认位置
        static int nextX = 0;
        static int nextY = 0;
        newEvent->setPositionX(nextX);
        newEvent->setPositionY(nextY);
        nextX += 150;
        if (nextX > 600) {
            nextX = 0;
            nextY += 100;
        }
    }
    
    // 添加到项目
    m_project->addEvent(newEvent);
    
    // 添加到场景
    m_graphicsScene->addEventItem(newEvent);
    
    // 刷新事件面板
    m_eventPanel->refreshEvents();
    
    // 发出修改信号
    emit workspaceModified();
    
    return newEvent->id();
}

bool MainWorkspace::deleteEvent(const QString &eventId)
{
    if (!m_project || eventId.isEmpty()) {
        return false;
    }
    
    // 确认删除
    QMessageBox::StandardButton result = QMessageBox::question(
        this,
        tr("Delete Event"),
        tr("Are you sure you want to delete this event?\n\n"
           "This will also remove all references to this event in other events."),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );
    
    if (result != QMessageBox::Yes) {
        return false;
    }
    
    // 从所有其他事件中移除对此事件的引用
    QMap<QString, QSharedPointer<Event>> events = m_project->events();
    QMapIterator<QString, QSharedPointer<Event>> it(events);
    while (it.hasNext()) {
        it.next();
        QSharedPointer<Event> event = it.value();
        if (event->childEventIds().contains(eventId)) {
            event->removeChildEventId(eventId);
        }
    }
    
    // 从场景移除
    m_graphicsScene->removeEventItem(eventId);
    
    // 从项目移除
    m_project->removeEvent(eventId);
    
    // 刷新事件面板
    m_eventPanel->refreshEvents();
    
    // 清除属性面板
    m_propertyPanel->clearEventProperties();
    
    // 发出修改信号
    emit workspaceModified();
    
    return true;
}

void MainWorkspace::updateEventDisplay(const QString &eventId)
{
    if (eventId.isEmpty()) {
        return;
    }
    
    // 刷新事件面板
    m_eventPanel->refreshEvents();
    
    // 更新图形场景中的显示
    EventGraphicsItem *item = m_graphicsScene->eventItem(eventId);
    if (item) {
        item->updateDisplay();
    }
}

QString MainWorkspace::generateUniqueEventName(const QString &baseName) const
{
    if (!m_project) {
        return baseName + " 1";
    }
    
    int counter = 1;
    QString name;
    bool unique;
    
    do {
        name = QString("%1 %2").arg(baseName).arg(counter);
        unique = true;
        
        // 检查是否已存在此名称
        QMap<QString, QSharedPointer<Event>> events = m_project->events();
        QMapIterator<QString, QSharedPointer<Event>> it(events);
        while (it.hasNext()) {
            it.next();
            if (it.value()->name() == name) {
                unique = false;
                break;
            }
        }
        
        counter++;
    } while (!unique);
    
    return name;
}

QString MainWorkspace::generateEventId() const
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}