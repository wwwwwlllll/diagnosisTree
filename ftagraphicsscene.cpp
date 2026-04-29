#include "ftagraphicsscene.h"
#include <QApplication>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsLineItem>
#include <QKeyEvent>
#include <QMessageBox>
#include <QUuid>
#include <QGraphicsSceneDragDropEvent>
#include <QMimeData>
#include <QDataStream>
#include <QPainter>
#include <QtMath>
#include <cmath>

FTAGraphicsScene::FTAGraphicsScene(QObject *parent)
    : QGraphicsScene(parent)
    , m_project(nullptr)
    , m_contextMenu(nullptr)
    , m_addEventMenu(nullptr)
    , m_addTopEventAction(nullptr)
    , m_addIntermediateEventAction(nullptr)
    , m_addBasicEventAction(nullptr)
    , m_addUndevelopedEventAction(nullptr)
    , m_deleteAction(nullptr)
    , m_editAction(nullptr)
    , m_connectAction(nullptr)
    , m_disconnectAction(nullptr)
    , m_isConnecting(false)
    , m_tempConnectionLine(nullptr)
    , m_isDragOver(false)
{
    // 设置场景大小
    setSceneRect(-2000, -2000, 4000, 4000);
    
    // 设置背景
    setBackgroundBrush(QBrush(QColor(250, 250, 250)));
    
    // 初始化右键菜单
    initContextMenu();
    
    // 连接选择变化信号
    connect(this, &QGraphicsScene::selectionChanged,
            this, &FTAGraphicsScene::selectionChanged);
}

FTAGraphicsScene::~FTAGraphicsScene()
{
    // 清理连接线
    qDeleteAll(m_connectionItems);
    m_connectionItems.clear();
    
    // 清理事件项（由场景自动管理，但映射需要清理）
    m_eventItems.clear();
    
    // 清理菜单
    delete m_contextMenu;
}

void FTAGraphicsScene::setProject(const QSharedPointer<Project> &project)
{
    m_project = project;
    refreshScene();
}

void FTAGraphicsScene::clearProject()
{
    m_project.clear();
    
    // 清理所有图形项
    clear();
    m_eventItems.clear();
    qDeleteAll(m_connectionItems);
    m_connectionItems.clear();
}

void FTAGraphicsScene::refreshScene()
{
    // 先清理
    clear();
    m_eventItems.clear();
    qDeleteAll(m_connectionItems);
    m_connectionItems.clear();
    
    if (!m_project) {
        return;
    }
    
    // 添加所有事件
    QMap<QString, QSharedPointer<Event>> events = m_project->events();
    QMapIterator<QString, QSharedPointer<Event>> it(events);
    while (it.hasNext()) {
        it.next();
        addEventItem(it.value());
    }
    
    // 创建所有连接线
    createAllConnections();
}

EventGraphicsItem* FTAGraphicsScene::addEventItem(QSharedPointer<Event> event)
{
    if (!event) {
        return nullptr;
    }
    
    // 检查是否已存在
    if (m_eventItems.contains(event->id())) {
        return m_eventItems[event->id()];
    }
    
    // 创建新的事件图形项
    EventGraphicsItem *item = new EventGraphicsItem(event);
    
    // 添加到场景
    addItem(item);
    
    // 添加到映射
    m_eventItems[event->id()] = item;
    
    // 连接信号
    connect(item, &EventGraphicsItem::doubleClicked,
            this, &FTAGraphicsScene::onEventItemDoubleClicked);
    connect(item, &EventGraphicsItem::deleteRequested,
            this, &FTAGraphicsScene::onEventItemDeleteRequested);
    connect(item, &EventGraphicsItem::editRequested,
            this, &FTAGraphicsScene::onEventItemEditRequested);
    connect(item, &EventGraphicsItem::positionChanged,
            this, &FTAGraphicsScene::onEventItemPositionChanged);
    
    return item;
}

void FTAGraphicsScene::removeEventItem(const QString &eventId)
{
    if (!m_eventItems.contains(eventId)) {
        return;
    }
    
    // 获取事件项
    EventGraphicsItem *item = m_eventItems[eventId];
    
    // 从映射中移除
    m_eventItems.remove(eventId);
    
    // 移除相关的连接线
    QList<ConnectionGraphicsItem*> itemsToRemove;
    for (ConnectionGraphicsItem *conn : m_connectionItems) {
        if (conn->parentEventId() == eventId || conn->childEventId() == eventId) {
            itemsToRemove.append(conn);
        }
    }
    
    for (ConnectionGraphicsItem *conn : itemsToRemove) {
        m_connectionItems.removeOne(conn);
        removeItem(conn);
        delete conn;
    }
    
    // 从场景移除并删除
    removeItem(item);
    delete item;
}

EventGraphicsItem* FTAGraphicsScene::eventItem(const QString &eventId) const
{
    return m_eventItems.value(eventId, nullptr);
}

QString FTAGraphicsScene::selectedEventId() const
{
    QList<QGraphicsItem*> selectedItems = this->selectedItems();
    for (QGraphicsItem *item : selectedItems) {
        EventGraphicsItem *eventItem = qgraphicsitem_cast<EventGraphicsItem*>(item);
        if (eventItem) {
            return eventItem->eventId();
        }
    }
    return QString();
}

void FTAGraphicsScene::startConnection(const QString &parentEventId, const QPointF &startPos)
{
    if (!m_eventItems.contains(parentEventId)) {
        return;
    }
    
    m_isConnecting = true;
    m_connectingParentId = parentEventId;
    m_connectionStartPos = startPos;
    
    // 创建临时连接线
    m_tempConnectionLine = new QGraphicsLineItem(
        QLineF(m_connectionStartPos, m_connectionStartPos)
    );
    m_tempConnectionLine->setPen(QPen(Qt::blue, 2, Qt::DashLine));
    m_tempConnectionLine->setZValue(100.0);
    addItem(m_tempConnectionLine);
}

void FTAGraphicsScene::completeConnection(const QString &childEventId)
{
    if (!m_isConnecting) {
        return;
    }
    
    if (m_connectingParentId.isEmpty() || childEventId.isEmpty()) {
        endConnection();
        return;
    }
    
    if (m_connectingParentId == childEventId) {
        endConnection();
        return;
    }
    
    // 发出连接创建信号
    emit connectionCreated(m_connectingParentId, childEventId);
    
    endConnection();
}

void FTAGraphicsScene::endConnection()
{
    m_isConnecting = false;
    m_connectingParentId.clear();
    
    // 移除临时连接线
    if (m_tempConnectionLine) {
        removeItem(m_tempConnectionLine);
        delete m_tempConnectionLine;
        m_tempConnectionLine = nullptr;
    }
}

void FTAGraphicsScene::cancelConnection()
{
    endConnection();
}

void FTAGraphicsScene::updateAllConnections()
{
    for (ConnectionGraphicsItem *conn : m_connectionItems) {
        conn->updatePosition();
    }
}

void FTAGraphicsScene::drawBackground(QPainter *painter, const QRectF &exposed)
{
    // 绘制背景网格
    painter->save();
    
    // 填充背景色
    painter->fillRect(exposed, QColor(250, 250, 250));
    
    // 绘制网格线
    QPen gridPen(QColor(230, 230, 230), 1, Qt::DotLine);
    painter->setPen(gridPen);
    
    qreal gridSize = 20.0;
    
    // 计算可见区域的网格范围
    qreal left = exposed.left();
    qreal right = exposed.right();
    qreal top = exposed.top();
    qreal bottom = exposed.bottom();
    
    // 对齐到网格
    left = std::floor(left / gridSize) * gridSize;
    right = std::ceil(right / gridSize) * gridSize;
    top = std::floor(top / gridSize) * gridSize;
    bottom = std::ceil(bottom / gridSize) * gridSize;
    
    // 绘制垂直线
    for (qreal x = left; x <= right; x += gridSize) {
        painter->drawLine(QLineF(x, top, x, bottom));
    }
    
    // 绘制水平线
    for (qreal y = top; y <= bottom; y += gridSize) {
        painter->drawLine(QLineF(left, y, right, y));
    }
    
    // 如果有拖拽悬停，绘制提示框
    if (m_isDragOver) {
        QPen hintPen(QColor(100, 150, 255), 2, Qt::DashLine);
        painter->setPen(hintPen);
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(m_dragPos.x() - 60, m_dragPos.y() - 30, 120, 60);
    }
    
    painter->restore();
}

void FTAGraphicsScene::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_isConnecting) {
        // 在连接模式下，检查是否点击了事件项
        QGraphicsItem *item = itemAt(event->scenePos(), QTransform());
        if (item) {
            EventGraphicsItem *eventItem = qgraphicsitem_cast<EventGraphicsItem*>(item);
            if (eventItem && eventItem->eventId() != m_connectingParentId) {
                // 发出连接创建信号
                emit connectionCreated(m_connectingParentId, eventItem->eventId());
            }
        }
        endConnection();
        return;
    }
    
    QGraphicsScene::mousePressEvent(event);
}

void FTAGraphicsScene::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_isConnecting && m_tempConnectionLine) {
        // 更新临时连接线
        QLineF line(m_connectionStartPos, event->scenePos());
        m_tempConnectionLine->setLine(line);
    }
    
    QGraphicsScene::mouseMoveEvent(event);
}

void FTAGraphicsScene::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsScene::mouseReleaseEvent(event);
    
    // 检查是否有移动操作，标记场景已修改
    if (event->button() == Qt::LeftButton) {
        QList<QGraphicsItem*> selectedItems = this->selectedItems();
        for (QGraphicsItem *item : selectedItems) {
            EventGraphicsItem *eventItem = qgraphicsitem_cast<EventGraphicsItem*>(item);
            if (eventItem) {
                emit sceneModified();
                break;
            }
        }
    }
}

void FTAGraphicsScene::dragEnterEvent(QGraphicsSceneDragDropEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-fta-symbol")) {
        event->acceptProposedAction();
        m_isDragOver = true;
        update();
    }
}

void FTAGraphicsScene::dragMoveEvent(QGraphicsSceneDragDropEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-fta-symbol")) {
        event->acceptProposedAction();
        m_dragPos = event->scenePos();
        update();
    }
}

void FTAGraphicsScene::dragLeaveEvent(QGraphicsSceneDragDropEvent *event)
{
    Q_UNUSED(event)
    m_isDragOver = false;
    update();
}

void FTAGraphicsScene::dropEvent(QGraphicsSceneDragDropEvent *event)
{
    const QMimeData *mimeData = event->mimeData();
    
    if (!mimeData->hasFormat("application/x-fta-symbol")) {
        return;
    }
    
    SymbolLibraryItem::SymbolType symbolType;
    bool isEvent;
    EventType eventType;
    GateType gateType;
    
    if (parseDragData(mimeData, symbolType, isEvent, eventType, gateType)) {
        QPointF dropPos = event->scenePos();
        
        // 发出添加事件请求
        emit addEventRequested(dropPos, eventType, gateType);
        
        event->acceptProposedAction();
    }
    
    m_isDragOver = false;
    update();
}

bool FTAGraphicsScene::parseDragData(const QMimeData *mimeData, 
                                      SymbolLibraryItem::SymbolType &symbolType,
                                      bool &isEvent,
                                      EventType &eventType,
                                      GateType &gateType)
{
    QByteArray data = mimeData->data("application/x-fta-symbol");
    QDataStream stream(data);
    
    int symbolTypeInt;
    QString displayName;
    int eventTypeInt;
    int gateTypeInt;
    
    stream >> symbolTypeInt;
    stream >> displayName;
    stream >> isEvent;
    
    if (isEvent) {
        stream >> eventTypeInt;
        eventType = static_cast<EventType>(eventTypeInt);
        gateType = GateType::AND;
    } else {
        stream >> gateTypeInt;
        gateType = static_cast<GateType>(gateTypeInt);
        eventType = EventType::IntermediateEvent;
    }
    
    symbolType = static_cast<SymbolLibraryItem::SymbolType>(symbolTypeInt);
    
    return true;
}

void FTAGraphicsScene::contextMenuEvent(QGraphicsSceneContextMenuEvent *event)
{
    if (!m_project) {
        return;
    }
    
    m_contextMenuPos = event->scenePos();
    
    // 检查点击的位置
    QGraphicsItem *item = itemAt(event->scenePos(), QTransform());
    bool clickedOnEvent = false;
    bool clickedOnConnection = false;
    
    if (item) {
        EventGraphicsItem *eventItem = qgraphicsitem_cast<EventGraphicsItem*>(item);
        ConnectionGraphicsItem *connItem = qgraphicsitem_cast<ConnectionGraphicsItem*>(item);
        
        if (eventItem) {
            clickedOnEvent = true;
            // 确保点击的项被选中
            clearSelection();
            eventItem->setSelected(true);
        } else if (connItem) {
            clickedOnConnection = true;
        }
    }
    
    // 更新菜单状态
    m_addEventMenu->setEnabled(true);
    m_deleteAction->setEnabled(clickedOnEvent);
    m_editAction->setEnabled(clickedOnEvent);
    m_connectAction->setEnabled(clickedOnEvent);
    m_disconnectAction->setEnabled(clickedOnConnection);
    
    // 显示菜单
    m_contextMenu->exec(event->screenPos());
}

void FTAGraphicsScene::selectionChanged()
{
    QString selectedId = selectedEventId();
    if (!selectedId.isEmpty()) {
        emit eventSelected(selectedId);
    }
}

void FTAGraphicsScene::onEventItemDoubleClicked(const QString &eventId)
{
    emit eventDoubleClicked(eventId);
}

void FTAGraphicsScene::onEventItemDeleteRequested(const QString &eventId)
{
    emit deleteEventRequested(eventId);
}

void FTAGraphicsScene::onEventItemEditRequested(const QString &eventId)
{
    emit editEventRequested(eventId);
}

void FTAGraphicsScene::onEventItemPositionChanged(const QString &eventId)
{
    Q_UNUSED(eventId)
    // 事件位置变化时，更新所有连接线
    updateAllConnections();
    emit sceneModified();
}

void FTAGraphicsScene::onAddTopEvent()
{
    emit addEventRequested(m_contextMenuPos, EventType::TopEvent);
}

void FTAGraphicsScene::onAddIntermediateEvent()
{
    emit addEventRequested(m_contextMenuPos, EventType::IntermediateEvent);
}

void FTAGraphicsScene::onAddBasicEvent()
{
    emit addEventRequested(m_contextMenuPos, EventType::BasicEvent);
}

void FTAGraphicsScene::onAddUndevelopedEvent()
{
    emit addEventRequested(m_contextMenuPos, EventType::UndevelopedEvent);
}

void FTAGraphicsScene::onDeleteSelected()
{
    QString selectedId = selectedEventId();
    if (!selectedId.isEmpty()) {
        emit deleteEventRequested(selectedId);
    }
}

void FTAGraphicsScene::onEditSelected()
{
    QString selectedId = selectedEventId();
    if (!selectedId.isEmpty()) {
        emit editEventRequested(selectedId);
    }
}

void FTAGraphicsScene::onConnectEvents()
{
    QString selectedId = selectedEventId();
    if (!selectedId.isEmpty() && m_eventItems.contains(selectedId)) {
        EventGraphicsItem *item = m_eventItems[selectedId];
        // 从节点底部中心开始连接
        QPointF startPos = item->pos() + QPointF(0, item->nodeHeight() / 2);
        startConnection(selectedId, startPos);
    }
}

void FTAGraphicsScene::onDisconnectEvents()
{
    // 简化处理：断开连接操作
    // 实际实现需要知道要断开哪个连接
}

void FTAGraphicsScene::initContextMenu()
{
    m_contextMenu = new QMenu();
    
    // 添加事件子菜单
    m_addEventMenu = m_contextMenu->addMenu(tr("Add Event"));
    
    m_addTopEventAction = m_addEventMenu->addAction(tr("Top Event"));
    m_addIntermediateEventAction = m_addEventMenu->addAction(tr("Intermediate Event"));
    m_addBasicEventAction = m_addEventMenu->addAction(tr("Basic Event"));
    m_addUndevelopedEventAction = m_addEventMenu->addAction(tr("Undeveloped Event"));
    
    m_contextMenu->addSeparator();
    
    m_editAction = m_contextMenu->addAction(tr("Edit"));
    m_deleteAction = m_contextMenu->addAction(tr("Delete"));
    
    m_contextMenu->addSeparator();
    
    m_connectAction = m_contextMenu->addAction(tr("Connect to..."));
    m_disconnectAction = m_contextMenu->addAction(tr("Disconnect"));
    
    // 连接菜单动作
    connect(m_addTopEventAction, &QAction::triggered,
            this, &FTAGraphicsScene::onAddTopEvent);
    connect(m_addIntermediateEventAction, &QAction::triggered,
            this, &FTAGraphicsScene::onAddIntermediateEvent);
    connect(m_addBasicEventAction, &QAction::triggered,
            this, &FTAGraphicsScene::onAddBasicEvent);
    connect(m_addUndevelopedEventAction, &QAction::triggered,
            this, &FTAGraphicsScene::onAddUndevelopedEvent);
    connect(m_editAction, &QAction::triggered,
            this, &FTAGraphicsScene::onEditSelected);
    connect(m_deleteAction, &QAction::triggered,
            this, &FTAGraphicsScene::onDeleteSelected);
    connect(m_connectAction, &QAction::triggered,
            this, &FTAGraphicsScene::onConnectEvents);
    connect(m_disconnectAction, &QAction::triggered,
            this, &FTAGraphicsScene::onDisconnectEvents);
}

void FTAGraphicsScene::createAllConnections()
{
    if (!m_project) {
        return;
    }
    
    // 遍历所有事件，创建连接线
    QMap<QString, QSharedPointer<Event>> events = m_project->events();
    QMapIterator<QString, QSharedPointer<Event>> it(events);
    while (it.hasNext()) {
        it.next();
        createConnectionsForEvent(it.value());
    }
}

void FTAGraphicsScene::createConnectionsForEvent(QSharedPointer<Event> event)
{
    if (!event) {
        return;
    }
    
    // 检查事件是否有父项
    QList<QString> childIds = event->childEventIds();
    for (const QString &childId : childIds) {
        // 检查子事件是否存在
        if (!m_eventItems.contains(event->id()) || !m_eventItems.contains(childId)) {
            continue;
        }
        
        // 创建连接线
        EventGraphicsItem *parentItem = m_eventItems[event->id()];
        EventGraphicsItem *childItem = m_eventItems[childId];
        
        ConnectionGraphicsItem *conn = new ConnectionGraphicsItem(parentItem, childItem);
        addItem(conn);
        m_connectionItems.append(conn);
    }
}

void FTAGraphicsScene::updateConnections()
{
    for (ConnectionGraphicsItem *conn : m_connectionItems) {
        conn->updatePosition();
    }
}
