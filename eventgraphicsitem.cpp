#include "eventgraphicsitem.h"
#include <QApplication>
#include <QGraphicsScene>
#include <QPainterPath>
#include <QMenu>
#include <QAction>
#include <QMessageBox>

EventGraphicsItem::EventGraphicsItem(QSharedPointer<Event> event, QGraphicsItem *parent)
    : QGraphicsItem(parent)
    , m_event(event)
    , m_nodeWidth(120.0)
    , m_nodeHeight(60.0)
    , m_isMoving(false)
    , m_contextMenu(nullptr)
    , m_editAction(nullptr)
    , m_deleteAction(nullptr)
{
    // 设置项标志
    setFlag(ItemIsSelectable, true);
    setFlag(ItemIsMovable, true);
    setFlag(ItemSendsGeometryChanges, true);
    
    // 设置Z值，使连接线在下方
    setZValue(10.0);
    
    // 初始化外观配置
    m_defaultPen = QPen(Qt::black, 2);
    m_selectedPen = QPen(Qt::blue, 3);
    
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
    } else {
        m_defaultBrush = QBrush(QColor(230, 230, 230));
        m_selectedBrush = QBrush(QColor(200, 200, 200));
    }
    
    m_textFont = QFont("Arial", 10, QFont::Normal);
    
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

QRectF EventGraphicsItem::boundingRect() const
{
    // 返回比实际节点稍大的边界矩形，包含边框和选中效果
    qreal penWidth = isSelected() ? m_selectedPen.width() : m_defaultPen.width();
    return QRectF(-m_nodeWidth/2 - penWidth, -m_nodeHeight/2 - penWidth,
                  m_nodeWidth + 2*penWidth, m_nodeHeight + 2*penWidth);
}

QPainterPath EventGraphicsItem::shape() const
{
    return getNodeShape();
}

void EventGraphicsItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(widget)
    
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
        QString gateSymbol;
        switch (m_event->gateType()) {
            case GateType::AND: gateSymbol = "&"; break;
            case GateType::OR: gateSymbol = "≥1"; break;
            case GateType::NOT: gateSymbol = "¬"; break;
            case GateType::XOR: gateSymbol = "=1"; break;
            case GateType::NAND: gateSymbol = "↑"; break;
            case GateType::NOR: gateSymbol = "↓"; break;
            case GateType::PriorityAND: gateSymbol = "P&"; break;
            case GateType::Inhibit: gateSymbol = "IH"; break;
            case GateType::SequenceEnforcing: gateSymbol = "SE"; break;
            default: gateSymbol = "?"; break;
        }
        
        // 在节点底部绘制门类型符号
        painter->setPen(Qt::darkGray);
        QFont smallFont = m_textFont;
        smallFont.setPointSize(8);
        painter->setFont(smallFont);
        
        QRectF gateRect(-m_nodeWidth/2, m_nodeHeight/2 - 15, m_nodeWidth, 15);
        painter->drawText(gateRect, Qt::AlignCenter, gateSymbol);
    }
    
    // 恢复画家状态
    painter->restore();
}

void EventGraphicsItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_isMoving = true;
        m_oldPosition = pos();
    }
    
    QGraphicsItem::mousePressEvent(event);
}

void EventGraphicsItem::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_isMoving) {
        // 允许移动
        QGraphicsItem::mouseMoveEvent(event);
    }
}

void EventGraphicsItem::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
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
        // 位置变化时更新场景（触发重绘连接线）
        scene()->update();
    }
    
    return QGraphicsItem::itemChange(change, value);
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

void EventGraphicsItem::initContextMenu()
{
    m_contextMenu = new QMenu();
    
    m_editAction = m_contextMenu->addAction(tr("Edit Event"));
    m_deleteAction = m_contextMenu->addAction(tr("Delete Event"));
    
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