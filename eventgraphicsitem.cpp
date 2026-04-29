#include "eventgraphicsitem.h"
#include <QApplication>
#include <QGraphicsScene>
#include <QPainterPath>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QGraphicsSceneHoverEvent>
#include <QCursor>
#include <QGraphicsScene>
#include <ftagraphicsscene.h>
#include <QtMath>

EventGraphicsItem::EventGraphicsItem(QSharedPointer<Event> event, QGraphicsItem *parent)
    : QObject()
    , QGraphicsItem(parent)
    , m_event(event)
    , m_nodeWidth(120.0)
    , m_nodeHeight(80.0)
    , m_defaultPen(Qt::black, 2)
    , m_selectedPen(Qt::blue, 3)
    , m_defaultBrush(QColor(230, 230, 230))
    , m_selectedBrush(QColor(200, 200, 200))
    , m_textFont("Arial", 9, QFont::Normal)
    , m_contextMenu(nullptr)
    , m_editAction(nullptr)
    , m_deleteAction(nullptr)
    , m_connectAction(nullptr)
    , m_isMoving(false)
    , m_hoveredConnectionPoint(static_cast<ConnectionPointType>(-1))
    , m_isConnectingMode(false)
{
    setFlag(ItemIsSelectable, true);
    setFlag(ItemIsMovable, true);
    setFlag(ItemSendsGeometryChanges, true);
    setAcceptHoverEvents(true);
    
    setZValue(10.0);
    
    m_connectionPointSize = 8.0;
    m_connectionPointPen = QPen(Qt::darkGray, 1);
    m_connectionPointBrush = QBrush(QColor(180, 180, 180));
    m_connectionPointHighlightBrush = QBrush(QColor(100, 150, 255));
    
    if (m_event) {
        switch (m_event->type()) {
            case EventType::TopEvent:
                m_defaultBrush = QBrush(QColor(255, 210, 210));
                m_selectedBrush = QBrush(QColor(255, 170, 170));
                break;
            case EventType::IntermediateEvent:
                m_defaultBrush = QBrush(QColor(210, 230, 255));
                m_selectedBrush = QBrush(QColor(170, 200, 255));
                break;
            case EventType::BasicEvent:
                m_defaultBrush = QBrush(QColor(210, 255, 210));
                m_selectedBrush = QBrush(QColor(170, 255, 170));
                break;
            case EventType::UndevelopedEvent:
                m_defaultBrush = QBrush(QColor(255, 255, 210));
                m_selectedBrush = QBrush(QColor(255, 255, 170));
                break;
            default:
                m_defaultBrush = QBrush(QColor(230, 230, 230));
                m_selectedBrush = QBrush(QColor(200, 200, 200));
                break;
        }
    }
    
    initContextMenu();
    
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
    
    setPos(m_event->positionX(), m_event->positionY());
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
    qreal penWidth = isSelected() ? m_selectedPen.width() : m_defaultPen.width();
    qreal extra = m_connectionPointSize + penWidth + 10;
    
    qreal width = m_nodeWidth;
    qreal height = m_nodeHeight;
    
    if (m_event && (m_event->type() == EventType::IntermediateEvent || m_event->type() == EventType::TopEvent)) {
        switch (m_event->gateType()) {
            case GateType::AND:
            case GateType::NAND:
            case GateType::PriorityAND:
            case GateType::SequenceEnforcing:
                width = m_nodeWidth * 0.9;
                height = m_nodeHeight * 0.9;
                break;
            case GateType::OR:
            case GateType::NOR:
            case GateType::XOR:
                width = m_nodeWidth * 0.9;
                height = m_nodeHeight * 0.9;
                break;
            case GateType::NOT:
                width = m_nodeWidth * 0.8;
                height = m_nodeHeight * 0.8;
                break;
            case GateType::Inhibit:
                width = m_nodeWidth * 1.0;
                height = m_nodeHeight * 0.9;
                break;
            default:
                break;
        }
    }
    
    return QRectF(-width/2 - extra, -height/2 - extra,
                  width + 2*extra, height + 2*extra);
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
    
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    
    QPen pen = isSelected() ? m_selectedPen : m_defaultPen;
    QBrush brush = isSelected() ? m_selectedBrush : m_defaultBrush;
    
    painter->setPen(pen);
    painter->setBrush(brush);
    
    QPainterPath shape = getNodeShape();
    painter->drawPath(shape);
    
    drawGateSymbol(painter);
    
    QString name = m_event->name();
    if (!name.isEmpty()) {
        painter->setPen(Qt::black);
        painter->setFont(m_textFont);
        
        QRectF textRect;
        if (isGateNode()) {
            textRect = QRectF(-m_nodeWidth/2 + 5, -m_nodeHeight/2 + 10,
                             m_nodeWidth - 10, m_nodeHeight - 20);
        } else {
            textRect = QRectF(-m_nodeWidth/2 + 8, -m_nodeHeight/2 + 8,
                             m_nodeWidth - 16, m_nodeHeight - 16);
        }
        
        painter->drawText(textRect, Qt::AlignCenter | Qt::TextWordWrap, name);
    }
    
    drawConnectionPoint(painter, ConnectionPointType::Top, m_hoveredConnectionPoint == ConnectionPointType::Top);
    drawConnectionPoint(painter, ConnectionPointType::Bottom, m_hoveredConnectionPoint == ConnectionPointType::Bottom);
    drawConnectionPoint(painter, ConnectionPointType::Left, m_hoveredConnectionPoint == ConnectionPointType::Left);
    drawConnectionPoint(painter, ConnectionPointType::Right, m_hoveredConnectionPoint == ConnectionPointType::Right);
    
    painter->restore();
}

bool EventGraphicsItem::isGateNode() const
{
    if (!m_event) return false;
    
    EventType type = m_event->type();
    if (type == EventType::IntermediateEvent) {
        return true;
    }
    if (type == EventType::TopEvent) {
        return true;
    }
    return false;
}

QPainterPath EventGraphicsItem::getNodeShape() const
{
    QPainterPath path;
    
    if (!m_event) {
        path.addRect(-m_nodeWidth/2, -m_nodeHeight/2, m_nodeWidth, m_nodeHeight);
        return path;
    }
    
    EventType eventType = m_event->type();
    
    if (eventType == EventType::BasicEvent) {
        path.addEllipse(-m_nodeWidth/2, -m_nodeHeight/2, m_nodeWidth, m_nodeHeight);
        return path;
    }
    
    if (eventType == EventType::UndevelopedEvent) {
        path.moveTo(0, -m_nodeHeight/2);
        path.lineTo(m_nodeWidth/2, 0);
        path.lineTo(0, m_nodeHeight/2);
        path.lineTo(-m_nodeWidth/2, 0);
        path.closeSubpath();
        return path;
    }
    
    if (eventType == EventType::TopEvent) {
        path.addRoundedRect(-m_nodeWidth/2, -m_nodeHeight/2, m_nodeWidth, m_nodeHeight, 8, 8);
        return path;
    }
    
    if (eventType == EventType::IntermediateEvent) {
        GateType gateType = m_event->gateType();
        path = getGateShapePath(gateType);
        return path;
    }
    
    path.addRect(-m_nodeWidth/2, -m_nodeHeight/2, m_nodeWidth, m_nodeHeight);
    return path;
}

QPainterPath EventGraphicsItem::getGateShapePath(GateType gateType) const
{
    QPainterPath path;
    
    qreal w = m_nodeWidth * 0.9;
    qreal h = m_nodeHeight * 0.9;
    qreal halfW = w / 2.0;
    qreal halfH = h / 2.0;
    
    switch (gateType) {
        case GateType::AND:
        case GateType::NAND:
        case GateType::PriorityAND:
        case GateType::SequenceEnforcing: {
            path.moveTo(-halfW, -halfH);
            path.lineTo(0, -halfH);
            QRectF arcRect(0 - halfH, -halfH, h, h);
            path.arcTo(arcRect, 90, -180);
            path.lineTo(-halfW, halfH);
            path.closeSubpath();
            break;
        }
            
        case GateType::OR:
        case GateType::NOR: {
            QPainterPath orPath;
            orPath.moveTo(-halfW, -halfH);
            orPath.quadTo(-halfW * 0.3, 0, -halfW, halfH);
            orPath.lineTo(halfW, halfH);
            orPath.quadTo(halfW * 0.3, 0, halfW, -halfH);
            orPath.closeSubpath();
            
            QPainterPath leftArc;
            QRectF leftArcRect(-halfW - halfH, -halfH, h, h);
            leftArc.arcTo(leftArcRect, 90, -180);
            
            path = orPath.subtracted(leftArc);
            break;
        }
            
        case GateType::XOR: {
            QPainterPath orPath;
            orPath.moveTo(-halfW, -halfH);
            orPath.quadTo(-halfW * 0.3, 0, -halfW, halfH);
            orPath.lineTo(halfW, halfH);
            orPath.quadTo(halfW * 0.3, 0, halfW, -halfH);
            orPath.closeSubpath();
            
            QPainterPath leftArc;
            QRectF leftArcRect(-halfW - halfH, -halfH, h, h);
            leftArc.arcTo(leftArcRect, 90, -180);
            
            QPainterPath leftArc2;
            QRectF leftArcRect2(-halfW - halfH + 8, -halfH, h, h);
            leftArc2.arcTo(leftArcRect2, 90, -180);
            
            QPainterPath xorArc;
            xorArc.addPath(leftArc);
            xorArc.addPath(leftArc2);
            
            path = orPath.subtracted(xorArc);
            break;
        }
            
        case GateType::NOT: {
            qreal triW = w * 0.7;
            qreal triH = h * 0.7;
            
            path.moveTo(-triW/2, -triH/2);
            path.lineTo(triW/2, 0);
            path.lineTo(-triW/2, triH/2);
            path.closeSubpath();
            break;
        }
            
        case GateType::Inhibit: {
            qreal hexW = w * 0.6;
            qreal hexH = h * 0.8;
            
            path.moveTo(-hexW/2, -hexH/2);
            path.lineTo(hexW/2, -hexH/2);
            path.lineTo(hexW/2 + 15, 0);
            path.lineTo(hexW/2, hexH/2);
            path.lineTo(-hexW/2, hexH/2);
            path.lineTo(-hexW/2 - 15, 0);
            path.closeSubpath();
            break;
        }
            
        default:
            path.addRect(-halfW, -halfH, w, h);
            break;
    }
    
    return path;
}

void EventGraphicsItem::drawGateSymbol(QPainter *painter) const
{
    if (!m_event) return;
    if (!isGateNode()) return;
    
    GateType gateType = m_event->gateType();
    qreal halfW = m_nodeWidth / 2.0;
    qreal halfH = m_nodeHeight / 2.0;
    
    painter->save();
    painter->setPen(QPen(Qt::darkBlue, 2));
    painter->setBrush(Qt::NoBrush);
    
    switch (gateType) {
        case GateType::NAND: {
            QPointF circleCenter(halfW * 0.55, 0);
            painter->setBrush(QBrush(Qt::white));
            painter->drawEllipse(circleCenter, 5, 5);
            break;
        }
            
        case GateType::NOR: {
            QPointF circleCenter(halfW * 0.55, 0);
            painter->setBrush(QBrush(Qt::white));
            painter->drawEllipse(circleCenter, 5, 5);
            break;
        }
            
        case GateType::NOT: {
            qreal triW = m_nodeWidth * 0.7;
            QPointF circleCenter(triW/2 + 8, 0);
            painter->setBrush(QBrush(Qt::white));
            painter->drawEllipse(circleCenter, 5, 5);
            break;
        }
            
        case GateType::XOR: {
            painter->setPen(QPen(Qt::darkBlue, 1, Qt::DashLine));
            QPainterPath leftArc;
            QRectF leftArcRect(-m_nodeWidth/2*0.9 - m_nodeHeight/2*0.8 + 8, -m_nodeHeight/2*0.9, m_nodeHeight*0.9, m_nodeHeight*0.9);
            leftArc.arcTo(leftArcRect, 90, -180);
            painter->drawPath(leftArc);
            break;
        }
            
        case GateType::PriorityAND: {
            QFont smallFont = m_textFont;
            smallFont.setPointSize(7);
            smallFont.setBold(true);
            painter->setFont(smallFont);
            painter->setPen(Qt::darkBlue);
            painter->drawText(QRectF(-m_nodeWidth/2*0.9, -m_nodeHeight/2*0.9 - 12, 
                                      m_nodeWidth*0.9, 12), 
                             Qt::AlignLeft | Qt::AlignBottom, "1");
            painter->drawText(QRectF(-m_nodeWidth/2*0.9, 0, 
                                      m_nodeWidth*0.9, 12), 
                             Qt::AlignLeft | Qt::AlignBottom, "2");
            break;
        }
            
        case GateType::Inhibit: {
            QFont smallFont = m_textFont;
            smallFont.setPointSize(7);
            smallFont.setBold(true);
            painter->setFont(smallFont);
            painter->setPen(Qt::darkRed);
            painter->drawText(QRectF(-m_nodeWidth/2*0.6 - 20, -10, 15, 20), 
                             Qt::AlignCenter, "C");
            break;
        }
            
        default:
            break;
    }
    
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
    
    painter->drawEllipse(QRectF(point.x() - halfSize, point.y() - halfSize, size, size));
    
    painter->restore();
}

QPointF EventGraphicsItem::getConnectionPointLocal(ConnectionPointType pointType) const
{
    qreal halfW = m_nodeWidth / 2.0;
    qreal halfH = m_nodeHeight / 2.0;
    
    if (isGateNode() && m_event) {
        GateType gateType = m_event->gateType();
        qreal gateW = m_nodeWidth * 0.9;
        qreal gateH = m_nodeHeight * 0.9;
        qreal gateHalfW = gateW / 2.0;
        qreal gateHalfH = gateH / 2.0;
        
        switch (gateType) {
            case GateType::AND:
            case GateType::NAND:
            case GateType::PriorityAND:
            case GateType::SequenceEnforcing:
                switch (pointType) {
                    case ConnectionPointType::Top:
                        return QPointF(-gateHalfW/2, -gateHalfH);
                    case ConnectionPointType::Bottom:
                        return QPointF(-gateHalfW/2, gateHalfH);
                    case ConnectionPointType::Left:
                        return QPointF(-gateHalfW, 0);
                    case ConnectionPointType::Right:
                        return QPointF(gateHalfH/2, 0);
                }
                break;
                
            case GateType::OR:
            case GateType::NOR:
            case GateType::XOR:
                switch (pointType) {
                    case ConnectionPointType::Top:
                        return QPointF(0, -gateHalfH);
                    case ConnectionPointType::Bottom:
                        return QPointF(0, gateHalfH);
                    case ConnectionPointType::Left:
                        return QPointF(-gateHalfW, 0);
                    case ConnectionPointType::Right:
                        return QPointF(gateHalfW, 0);
                }
                break;
                
            case GateType::NOT:
                switch (pointType) {
                    case ConnectionPointType::Top:
                        return QPointF(-gateW*0.35, -gateH*0.35);
                    case ConnectionPointType::Bottom:
                        return QPointF(-gateW*0.35, gateH*0.35);
                    case ConnectionPointType::Left:
                        return QPointF(-gateW*0.35, 0);
                    case ConnectionPointType::Right:
                        return QPointF(gateW*0.4 + 8, 0);
                }
                break;
                
            case GateType::Inhibit:
                switch (pointType) {
                    case ConnectionPointType::Top:
                        return QPointF(0, -gateH*0.4);
                    case ConnectionPointType::Bottom:
                        return QPointF(0, gateH*0.4);
                    case ConnectionPointType::Left:
                        return QPointF(-gateW*0.3 - 15, 0);
                    case ConnectionPointType::Right:
                        return QPointF(gateW*0.3 + 15, 0);
                }
                break;
                
            default:
                break;
        }
    }
    
    switch (pointType) {
        case ConnectionPointType::Top:
            return QPointF(0, -halfH);
        case ConnectionPointType::Bottom:
            return QPointF(0, halfH);
        case ConnectionPointType::Left:
            return QPointF(-halfW, 0);
        case ConnectionPointType::Right:
            return QPointF(halfW, 0);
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

bool EventGraphicsItem::isSceneInConnectingMode() const
{
    QGraphicsScene *s = scene();
    if (!s) return false;
    
    FTAGraphicsScene *ftaScene = dynamic_cast<FTAGraphicsScene*>(s);
    if (!ftaScene) return false;
    
    return ftaScene->isConnecting();
}

void EventGraphicsItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        if (isSceneInConnectingMode()) {
            QGraphicsScene *s = scene();
            FTAGraphicsScene *ftaScene = dynamic_cast<FTAGraphicsScene*>(s);
            if (ftaScene && ftaScene->connectingParentId() != m_event->id()) {
                ftaScene->completeConnection(m_event->id());
                return;
            }
        }
        
        ConnectionPointType pointType;
        if (isOnConnectionPoint(event->scenePos(), pointType)) {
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
        return;
    }
    
    if (m_isMoving) {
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
    
    if (m_contextMenu) {
        m_contextMenu->exec(event->screenPos());
    }
}

QVariant EventGraphicsItem::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemPositionHasChanged && scene() && m_event) {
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
        if (m_hoveredConnectionPoint != pointType) {
            m_hoveredConnectionPoint = pointType;
            setCursor(Qt::CrossCursor);
            update();
        }
    } else {
        if (m_hoveredConnectionPoint != static_cast<ConnectionPointType>(-1)) {
            m_hoveredConnectionPoint = static_cast<ConnectionPointType>(-1);
            setCursor(Qt::OpenHandCursor);
            update();
        }
    }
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
            path.moveTo(centerX - width/2, centerY - height/2);
            path.lineTo(centerX + width/4, centerY - height/2);
            path.arcTo(centerX - width/4, centerY - height/2, width/2, height, 90, -180);
            path.lineTo(centerX - width/2, centerY + height/2);
            path.closeSubpath();
            break;
            
        case GateType::OR:
            path.moveTo(centerX - width/2, centerY - height/2);
            path.quadTo(centerX - width/4, centerY, centerX - width/2, centerY + height/2);
            path.lineTo(centerX + width/2, centerY + height/2);
            path.quadTo(centerX + width/4, centerY, centerX + width/2, centerY - height/2);
            path.closeSubpath();
            break;
            
        default:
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
    
    if (fm.horizontalAdvance(text) <= maxWidth) {
        return font.pointSize();
    }
    
    while (font.pointSize() > 6) {
        font.setPointSize(font.pointSize() - 1);
        QFontMetrics fmNew(font);
        if (fmNew.horizontalAdvance(text) <= maxWidth) {
            return font.pointSize();
        }
    }
    
    return 6;
}
