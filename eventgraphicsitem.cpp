#include "eventgraphicsitem.h"
#include <QApplication>
#include <QGraphicsScene>
#include <QPainterPath>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QGraphicsSceneHoverEvent>
#include <QCursor>

EventGraphicsItem::EventGraphicsItem(QSharedPointer<Event> event, QGraphicsItem *parent)
    : QObject()
    , QGraphicsItem(parent)
    , m_event(event)
    , m_nodeWidth(120.0)
    , m_nodeHeight(60.0)
    , m_defaultPen(Qt::black, 2)
    , m_selectedPen(Qt::blue, 3)
    , m_defaultBrush(QColor(230, 230, 230))
    , m_selectedBrush(QColor(200, 200, 200))
    , m_textFont("Arial", 10, QFont::Normal)
    , m_contextMenu(nullptr)
    , m_editAction(nullptr)
    , m_deleteAction(nullptr)
    , m_connectAction(nullptr)
    , m_isMoving(false)
    , m_hoveredConnectionPoint(static_cast<ConnectionPointType>(-1))
    , m_isConnectingMode(false)
{
    // 设置项标志
    setFlag(ItemIsSelectable, true);
    setFlag(ItemIsMovable, true);
    setFlag(ItemSendsGeometryChanges, true);
    setAcceptHoverEvents(true);
    
    // 设置Z值，使连接线在下方
    setZValue(10.0);
    
    // 初始化连接点配置
    m_connectionPointSize = 8.0;
    m_connectionPointPen = QPen(Qt::darkGray, 1);
    m_connectionPointBrush = QBrush(QColor(180, 180, 180));
    m_connectionPointHighlightBrush = QBrush(QColor(100, 150, 255));
    
    // 根据事件类型设置不同的颜色
    if (m_event) {
        switch (m_event->type()) {
            case EventType::TopEvent:
                m_defaultBrush = QBrush(QColor(255, 200, 200));  // 浅红色
                m_selectedBrush = QBrush(QColor(255, 150, 150));
                break;
            case EventType::IntermediateEvent:
                m_defaultBrush = QBrush(QColor(200, 220, 255));  // 浅蓝色
                m_selectedBrush = QBrush(QColor(150, 180, 255));
                break;
            case EventType::BasicEvent:
                m_defaultBrush = QBrush(QColor(200, 255, 200));  // 浅绿色
                m_selectedBrush = QBrush(QColor(150, 255, 150));
                break;
            case EventType::UndevelopedEvent:
                m_defaultBrush = QBrush(QColor(255, 255, 200));  // 浅黄色
                m_selectedBrush = QBrush(QColor(255, 255, 150));
                break;
            default:
                m_defaultBrush = QBrush(QColor(230, 230, 230));  // 浅灰色
                m_selectedBrush = QBrush(QColor(200, 200, 200));
                break;
        }
    }
    
    // 初始化右键菜单
    initContextMenu();
    
    // 如果事件有位置信息，设置位置
    if (m_event) {
        setPos(m_event->positionX(), m_event->positionY());
    }
}

EventGraphicsItem::~EventGraphicsItem()
{
    delete m_contextMenu;
}

void EventGraphicsItem::updateDisplay()
{
    if (!m_event) {
        return;
    }
    
    // 更新位置
    setPos(m_event->positionX(), m_event->positionY());
    
    // 重新绘制
    update();
}

QPointF EventGraphicsItem::getConnectionPoint(ConnectionPointType pointType) const
{
    return mapToScene(getConnectionPointLocal(pointType));
}

QPointF EventGraphicsItem::getNearestConnectionPoint(const QPointF &scenePos) const
{
    QPointF localPos = mapFromScene(scenePos);
    
    qreal minDist = 1e9;
    ConnectionPointType nearestType = ConnectionPointType::Bottom;
    
    QList<ConnectionPointType> allTypes = {
        ConnectionPointType::Top,
        ConnectionPointType::Bottom,
        ConnectionPointType::Left,
        ConnectionPointType::Right
    };
    
    for (ConnectionPointType type : allTypes) {
        QPointF point = getConnectionPointLocal(type);
        qreal dist = QLineF(localPos, point).length();
        if (dist < minDist) {
            minDist = dist;
            nearestType = type;
        }
    }
    
    return getConnectionPoint(nearestType);
}

bool EventGraphicsItem::isOnConnectionPoint(const QPointF &scenePos, ConnectionPointType &pointType) const
{
    QPointF localPos = mapFromScene(scenePos);
    qreal hitRadius = m_connectionPointSize * 1.5;
    
    QList<ConnectionPointType> allTypes = {
        ConnectionPointType::Top,
        ConnectionPointType::Bottom,
        ConnectionPointType::Left,
        ConnectionPointType::Right
    };
    
    for (ConnectionPointType type : allTypes) {
        QPointF point = getConnectionPointLocal(type);
        qreal dist = QLineF(localPos, point).length();
        if (dist <= hitRadius) {
            pointType = type;
            return true;
        }
    }
    
    return false;
}

QRectF EventGraphicsItem::boundingRect() const
{
    // 返回比实际节点稍大的边界矩形，包含边框、选中效果和连接点
    qreal penWidth = isSelected() ? m_selectedPen.width() : m_defaultPen.width();
    qreal extra = m_connectionPointSize + penWidth;
    return QRectF(-m_nodeWidth/2 - extra, -m_nodeHeight/2 - extra,
                  m_nodeWidth + 2*extra, m_nodeHeight + 2*extra);
}

QPainterPath EventGraphicsItem::shape() const
{
    return getNodeShape();
}

void EventGraphicsItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget)
    Q_UNUSED(option)
    
    if (!m_event) {
        return;
    }
    
    // 保存画家状态
    painter->save();
    
    // 设置抗锯齿
    painter->setRenderHint(QPainter::Antialiasing);
    
    // 选择画笔和画刷
    QPen pen = isSelected() ? m_selectedPen : m_defaultPen;
    QBrush brush = isSelected() ? m_selectedBrush : m_defaultBrush;
    
    painter->setPen(pen);
    painter->setBrush(brush);
    
    // 绘制节点形状
    QPainterPath shape = getNodeShape();
    painter->drawPath(shape);
    
    // 绘制事件名称
    QString name = m_event->name();
    if (!name.isEmpty()) {
        painter->setPen(Qt::black);
        painter->setFont(m_textFont);
        
        // 计算文本区域（留出边距）
        QRectF textRect(-m_nodeWidth/2 + 8, -m_nodeHeight/2 + 8,
                       m_nodeWidth - 16, m_nodeHeight - 16);
        
        // 绘制文本，居中对齐，自动换行
        painter->drawText(textRect, Qt::AlignCenter | Qt::TextWordWrap, name);
    }
    
    // 绘制门类型指示（仅对顶部事件和中间事件）
    if (m_event->type() == EventType::TopEvent || m_event->type() == EventType::IntermediateEvent) {
        QString gateSymbol = getGateSymbol();
        
        // 在节点底部绘制门类型符号
        painter->setPen(Qt::darkGray);
        QFont smallFont = m_textFont;
        smallFont.setPointSize(8);
        painter->setFont(smallFont);
        
        QRectF gateRect(-m_nodeWidth/2, m_nodeHeight/2 - 15, m_nodeWidth, 15);
        painter->drawText(gateRect, Qt::AlignCenter, gateSymbol);
    }
    
    // 绘制连接点
    drawConnectionPoint(painter, ConnectionPointType::Top, m_hoveredConnectionPoint == ConnectionPointType::Top);
    drawConnectionPoint(painter, ConnectionPointType::Bottom, m_hoveredConnectionPoint == ConnectionPointType::Bottom);
    drawConnectionPoint(painter, ConnectionPointType::Left, m_hoveredConnectionPoint == ConnectionPointType::Left);
    drawConnectionPoint(painter, ConnectionPointType::Right, m_hoveredConnectionPoint == ConnectionPointType::Right);
    
    // 恢复画家状态
    painter->restore();
}

void EventGraphicsItem::drawConnectionPoint(QPainter *painter, ConnectionPointType pointType, bool isHighlighted)
{
    QPointF point = getConnectionPointLocal(pointType);
    qreal size = m_connectionPointSize;
    qreal halfSize = size / 2.0;
    
    painter->save();
    
    if (isHighlighted) {
        painter->setPen(QPen(QColor(100, 150, 255), 2));
        painter->setBrush(m_connectionPointHighlightBrush);
    } else {
        painter->setPen(m_connectionPointPen);
        painter->setBrush(m_connectionPointBrush);
    }
    
    // 绘制圆形连接点
    painter->drawEllipse(QRectF(point.x() - halfSize, point.y() - halfSize, size, size));
    
    painter->restore();
}

QPointF EventGraphicsItem::getConnectionPointLocal(ConnectionPointType pointType) const
{
    switch (pointType) {
        case ConnectionPointType::Top:
            return QPointF(0, -m_nodeHeight/2);
        case ConnectionPointType::Bottom:
            return QPointF(0, m_nodeHeight/2);
        case ConnectionPointType::Left:
            return QPointF(-m_nodeWidth/2, 0);
        case ConnectionPointType::Right:
            return QPointF(m_nodeWidth/2, 0);
        default:
            return QPointF(0, 0);
    }
}

QString EventGraphicsItem::getGateSymbol() const
{
    if (!m_event) {
        return "?";
    }
    
    switch (m_event->gateType()) {
        case GateType::AND: return "&";
        case GateType::OR: return "≥1";
        case GateType::NOT: return "¬";
        case GateType::XOR: return "=1";
        case GateType::NAND: return "↑";
        case GateType::NOR: return "↓";
        case GateType::PriorityAND: return "P&";
        case GateType::Inhibit: return "IH";
        case GateType::SequenceEnforcing: return "SE";
        default: return "?";
    }
}

void EventGraphicsItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        ConnectionPointType pointType;
        if (isOnConnectionPoint(event->scenePos(), pointType)) {
            // 点击在连接点上，开始连接模式
            m_isConnectingMode = true;
            QPointF startPos = getConnectionPoint(pointType);
            emit startConnection(eventId(), startPos);
            return;
        }
        
        m_isMoving = true;
        m_oldPosition = pos();
    }
    
    QGraphicsItem::mousePressEvent(event);
}

void EventGraphicsItem::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_isConnectingMode) {
        // 在连接模式下，不移动节点
        return;
    }
    
    if (m_isMoving) {
        // 允许移动
        QGraphicsItem::mouseMoveEvent(event);
    }
}

void EventGraphicsItem::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_isConnectingMode) {
        m_isConnectingMode = false;
        return;
    }
    
    if (m_isMoving && m_event) {
        // 更新事件的位置信息
        m_event->setPositionX(pos().x());
        m_event->setPositionY(pos().y());
    }
    
    m_isMoving = false;
    QGraphicsItem::mouseReleaseEvent(event);
}

void EventGraphicsItem::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event)
    
    if (m_event) {
        emit doubleClicked(m_event->id());
    }
    
    QGraphicsItem::mouseDoubleClickEvent(event);
}

void EventGraphicsItem::contextMenuEvent(QGraphicsSceneContextMenuEvent *event)
{
    if (!m_event) {
        return;
    }
    
    // 显示右键菜单
    if (m_contextMenu) {
        m_contextMenu->exec(event->screenPos());
    }
}

QVariant EventGraphicsItem::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemPositionHasChanged && scene() && m_event) {
        // 位置变化时发出信号
        emit positionChanged(m_event->id());
    }
    
    return QGraphicsItem::itemChange(change, value);
}

void EventGraphicsItem::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event)
    setCursor(Qt::OpenHandCursor);
}

void EventGraphicsItem::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event)
    setCursor(Qt::ArrowCursor);
    m_hoveredConnectionPoint = static_cast<ConnectionPointType>(-1);
    update();
}

void EventGraphicsItem::hoverMoveEvent(QGraphicsSceneHoverEvent *event)
{
    ConnectionPointType pointType;
    if (isOnConnectionPoint(event->scenePos(), pointType)) {
        // 鼠标悬停在连接点上
        if (m_hoveredConnectionPoint != pointType) {
            m_hoveredConnectionPoint = pointType;
            setCursor(Qt::CrossCursor);
            update();
        }
    } else {
        // 鼠标不在连接点上
        if (m_hoveredConnectionPoint != static_cast<ConnectionPointType>(-1)) {
            m_hoveredConnectionPoint = static_cast<ConnectionPointType>(-1);
            setCursor(Qt::OpenHandCursor);
            update();
        }
    }
}

QPainterPath EventGraphicsItem::getNodeShape() const
{
    QPainterPath path;
    
    if (!m_event) {
        // 默认矩形
        path.addRect(-m_nodeWidth/2, -m_nodeHeight/2, m_nodeWidth, m_nodeHeight);
        return path;
    }
    
    switch (m_event->type()) {
        case EventType::TopEvent:
        case EventType::IntermediateEvent:
            // 矩形，顶部事件可以有圆角
            if (m_event->type() == EventType::TopEvent) {
                path.addRoundedRect(-m_nodeWidth/2, -m_nodeHeight/2, m_nodeWidth, m_nodeHeight, 5, 5);
            } else {
                path.addRect(-m_nodeWidth/2, -m_nodeHeight/2, m_nodeWidth, m_nodeHeight);
            }
            break;
            
        case EventType::BasicEvent:
            // 圆形
            path.addEllipse(-m_nodeWidth/2, -m_nodeHeight/2, m_nodeWidth, m_nodeHeight);
            break;
            
        case EventType::UndevelopedEvent:
            // 菱形
            path.moveTo(0, -m_nodeHeight/2);
            path.lineTo(m_nodeWidth/2, 0);
            path.lineTo(0, m_nodeHeight/2);
            path.lineTo(-m_nodeWidth/2, 0);
            path.closeSubpath();
            break;
            
        default:
            // 默认矩形
            path.addRect(-m_nodeWidth/2, -m_nodeHeight/2, m_nodeWidth, m_nodeHeight);
            break;
    }
    
    return path;
}

QPainterPath EventGraphicsItem::getGateShape() const
{
    QPainterPath path;
    
    if (!m_event) {
        return path;
    }
    
    qreal centerX = 0;
    qreal centerY = 0;
    qreal width = m_nodeWidth * 0.7;
    qreal height = m_nodeHeight * 0.7;
    
    switch (m_event->gateType()) {
        case GateType::AND:
            // 与门：D形
            path.moveTo(centerX - width/2, centerY - height/2);
            path.lineTo(centerX + width/4, centerY - height/2);
            path.arcTo(centerX - width/4, centerY - height/2, width/2, height, 90, -180);
            path.lineTo(centerX - width/2, centerY + height/2);
            path.closeSubpath();
            break;
            
        case GateType::OR:
            // 或门：月牙形
            path.moveTo(centerX - width/2, centerY - height/2);
            path.quadTo(centerX - width/4, centerY, centerX - width/2, centerY + height/2);
            path.lineTo(centerX + width/2, centerY + height/2);
            path.quadTo(centerX + width/4, centerY, centerX + width/2, centerY - height/2);
            path.closeSubpath();
            break;
            
        default:
            // 默认矩形
            path.addRect(centerX - width/2, centerY - height/2, width, height);
            break;
    }
    
    return path;
}

void EventGraphicsItem::initContextMenu()
{
    m_contextMenu = new QMenu();
    
    m_editAction = m_contextMenu->addAction(tr("Edit Event"));
    m_deleteAction = m_contextMenu->addAction(tr("Delete Event"));
    m_connectAction = m_contextMenu->addAction(tr("Connect to..."));
    
    // 连接菜单动作
    connect(m_editAction, &QAction::triggered, [this]() {
        if (m_event) {
            emit editRequested(m_event->id());
        }
    });
    
    connect(m_deleteAction, &QAction::triggered, [this]() {
        if (m_event) {
            emit deleteRequested(m_event->id());
        }
    });
    
    connect(m_connectAction, &QAction::triggered, [this]() {
        if (m_event) {
            QPointF startPos = getConnectionPoint(ConnectionPointType::Bottom);
            emit startConnection(m_event->id(), startPos);
        }
    });
}

int EventGraphicsItem::calculateFontSize(const QString &text, qreal maxWidth) const
{
    QFont font = m_textFont;
    QFontMetrics fm(font);
    
    // 如果文本已经适合，返回当前大小
    if (fm.horizontalAdvance(text) <= maxWidth) {
        return font.pointSize();
    }
    
    // 逐步减小字体大小直到适合
    while (font.pointSize() > 6) {
        font.setPointSize(font.pointSize() - 1);
        QFontMetrics fmNew(font);
        if (fmNew.horizontalAdvance(text) <= maxWidth) {
            return font.pointSize();
        }
    }
    
    return 6;  // 最小字体大小
}
