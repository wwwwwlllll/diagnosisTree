#include "symbollibraryitem.h"
#include <QPainter>
#include <QPainterPath>
#include <QApplication>
#include <QMimeData>
#include <QDrag>

SymbolLibraryItem::SymbolLibraryItem(SymbolType symbolType, const QString &displayName, QWidget *parent)
    : QWidget(parent)
    , m_symbolType(symbolType)
    , m_displayName(displayName)
    , m_isHovered(false)
{
    // 设置固定大小
    setFixedSize(100, 80);
    
    // 启用鼠标追踪
    setMouseTracking(true);
    
    // 设置样式提示
    setAttribute(Qt::WA_StyledBackground, true);
}

SymbolLibraryItem::~SymbolLibraryItem()
{
}

EventType SymbolLibraryItem::eventType() const
{
    switch (m_symbolType) {
        case SymbolType::TopEvent:
            return EventType::TopEvent;
        case SymbolType::IntermediateEvent:
            return EventType::IntermediateEvent;
        case SymbolType::BasicEvent:
            return EventType::BasicEvent;
        case SymbolType::UndevelopedEvent:
            return EventType::UndevelopedEvent;
        default:
            return EventType::IntermediateEvent;
    }
}

GateType SymbolLibraryItem::gateType() const
{
    switch (m_symbolType) {
        case SymbolType::GateAND:
            return GateType::AND;
        case SymbolType::GateOR:
            return GateType::OR;
        case SymbolType::GateNOT:
            return GateType::NOT;
        case SymbolType::GateXOR:
            return GateType::XOR;
        case SymbolType::GateNAND:
            return GateType::NAND;
        case SymbolType::GateNOR:
            return GateType::NOR;
        case SymbolType::GatePriorityAND:
            return GateType::PriorityAND;
        case SymbolType::GateInhibit:
            return GateType::Inhibit;
        case SymbolType::GateSequence:
            return GateType::SequenceEnforcing;
        default:
            return GateType::AND;
    }
}

bool SymbolLibraryItem::isEventSymbol() const
{
    return m_symbolType == SymbolType::TopEvent ||
           m_symbolType == SymbolType::IntermediateEvent ||
           m_symbolType == SymbolType::BasicEvent ||
           m_symbolType == SymbolType::UndevelopedEvent;
}

bool SymbolLibraryItem::isGateSymbol() const
{
    return !isEventSymbol();
}

void SymbolLibraryItem::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 绘制背景
    QColor bgColor = m_isHovered ? QColor(230, 240, 255) : QColor(250, 250, 250);
    painter.fillRect(rect(), bgColor);
    
    // 绘制边框
    QPen borderPen = m_isHovered ? QPen(QColor(100, 150, 255), 2) : QPen(QColor(200, 200, 200), 1);
    painter.setPen(borderPen);
    painter.drawRect(rect().adjusted(1, 1, -1, -1));
    
    // 绘制符号图标（上半部分）
    QRect iconRect(10, 5, 80, 45);
    drawSymbolIcon(&painter, iconRect);
    
    // 绘制名称（下半部分）
    painter.setPen(Qt::black);
    QFont nameFont("Arial", 9, QFont::Normal);
    painter.setFont(nameFont);
    
    QRect nameRect(5, 50, 90, 25);
    painter.drawText(nameRect, Qt::AlignCenter | Qt::TextWordWrap, m_displayName);
}

void SymbolLibraryItem::drawSymbolIcon(QPainter *painter, const QRect &rect)
{
    painter->save();
    
    // 设置画笔和画刷
    QPen pen(Qt::black, 2);
    painter->setPen(pen);
    
    QBrush brush;
    switch (m_symbolType) {
        case SymbolType::TopEvent:
            brush = QBrush(QColor(255, 200, 200));  // 浅红色
            break;
        case SymbolType::IntermediateEvent:
            brush = QBrush(QColor(200, 220, 255));  // 浅蓝色
            break;
        case SymbolType::BasicEvent:
            brush = QBrush(QColor(200, 255, 200));  // 浅绿色
            break;
        case SymbolType::UndevelopedEvent:
            brush = QBrush(QColor(255, 255, 200));  // 浅黄色
            break;
        default:
            brush = QBrush(QColor(230, 230, 230));  // 浅灰色
            break;
    }
    painter->setBrush(brush);
    
    // 获取中心点
    qreal centerX = rect.center().x();
    qreal centerY = rect.center().y();
    qreal width = rect.width() * 0.7;
    qreal height = rect.height() * 0.7;
    
    // 根据符号类型绘制不同形状
    QPainterPath path;
    QString symbolText;
    
    switch (m_symbolType) {
        // 事件类型
        case SymbolType::TopEvent:
            // 圆角矩形
            path.addRoundedRect(centerX - width/2, centerY - height/2, width, height, 5, 5);
            break;
            
        case SymbolType::IntermediateEvent:
            // 矩形
            path.addRect(centerX - width/2, centerY - height/2, width, height);
            break;
            
        case SymbolType::BasicEvent:
            // 圆形
            path.addEllipse(centerX - width/2, centerY - height/2, width, height);
            break;
            
        case SymbolType::UndevelopedEvent:
            // 菱形
            path.moveTo(centerX, centerY - height/2);
            path.lineTo(centerX + width/2, centerY);
            path.lineTo(centerX, centerY + height/2);
            path.lineTo(centerX - width/2, centerY);
            path.closeSubpath();
            break;
            
        // 逻辑门类型 - 使用特殊形状
        case SymbolType::GateAND:
            // 与门：D形
            path.moveTo(centerX - width/2, centerY - height/2);
            path.lineTo(centerX + width/4, centerY - height/2);
            path.arcTo(centerX - width/4, centerY - height/2, width/2, height, 90, -180);
            path.lineTo(centerX - width/2, centerY + height/2);
            path.closeSubpath();
            symbolText = "&";
            break;
            
        case SymbolType::GateOR:
            // 或门：月牙形
            path.moveTo(centerX - width/2, centerY - height/2);
            path.quadTo(centerX - width/4, centerY, centerX - width/2, centerY + height/2);
            path.lineTo(centerX + width/2, centerY + height/2);
            path.quadTo(centerX + width/4, centerY, centerX + width/2, centerY - height/2);
            path.closeSubpath();
            symbolText = "≥1";
            break;
            
        case SymbolType::GateNOT:
            // 非门：三角形加小圆圈
            path.moveTo(centerX - width/2, centerY - height/3);
            path.lineTo(centerX + width/3, centerY);
            path.lineTo(centerX - width/2, centerY + height/3);
            path.closeSubpath();
            symbolText = "¬";
            break;
            
        case SymbolType::GateXOR:
            // 异或门：类似或门但有特殊标识
            path.moveTo(centerX - width/2, centerY - height/2);
            path.quadTo(centerX - width/4, centerY, centerX - width/2, centerY + height/2);
            path.lineTo(centerX + width/2, centerY + height/2);
            path.quadTo(centerX + width/4, centerY, centerX + width/2, centerY - height/2);
            path.closeSubpath();
            symbolText = "=1";
            break;
            
        case SymbolType::GatePriorityAND:
            // 优先与门：类似与门但有优先级标识
            path.moveTo(centerX - width/2, centerY - height/2);
            path.lineTo(centerX + width/4, centerY - height/2);
            path.arcTo(centerX - width/4, centerY - height/2, width/2, height, 90, -180);
            path.lineTo(centerX - width/2, centerY + height/2);
            path.closeSubpath();
            symbolText = "P&";
            break;
            
        case SymbolType::GateInhibit:
            // 禁门：六边形加条件标识
            path.moveTo(centerX - width/3, centerY - height/2);
            path.lineTo(centerX + width/3, centerY - height/2);
            path.lineTo(centerX + width/2, centerY);
            path.lineTo(centerX + width/3, centerY + height/2);
            path.lineTo(centerX - width/3, centerY + height/2);
            path.lineTo(centerX - width/2, centerY);
            path.closeSubpath();
            symbolText = "IH";
            break;
            
        case SymbolType::GateSequence:
            // 顺序门：类似与门但有序号
            path.moveTo(centerX - width/2, centerY - height/2);
            path.lineTo(centerX + width/4, centerY - height/2);
            path.arcTo(centerX - width/4, centerY - height/2, width/2, height, 90, -180);
            path.lineTo(centerX - width/2, centerY + height/2);
            path.closeSubpath();
            symbolText = "1→n";
            break;
            
        default:
            // 默认矩形
            path.addRect(centerX - width/2, centerY - height/2, width, height);
            break;
    }
    
    // 绘制路径
    painter->drawPath(path);
    
    // 绘制符号文本（如果有）
    if (!symbolText.isEmpty()) {
        painter->setPen(Qt::darkBlue);
        QFont symbolFont("Arial", 8, QFont::Bold);
        painter->setFont(symbolFont);
        painter->drawText(rect, Qt::AlignCenter, symbolText);
    }
    
    painter->restore();
}

QString SymbolLibraryItem::getSymbolDescription() const
{
    switch (m_symbolType) {
        case SymbolType::TopEvent:
            return tr("Top Event: The highest level event in the fault tree");
        case SymbolType::IntermediateEvent:
            return tr("Intermediate Event: Event that can be further decomposed");
        case SymbolType::BasicEvent:
            return tr("Basic Event: Lowest level event, no further decomposition");
        case SymbolType::UndevelopedEvent:
            return tr("Undeveloped Event: Event not fully analyzed");
        case SymbolType::GateAND:
            return tr("AND Gate: All inputs must occur for output to occur");
        case SymbolType::GateOR:
            return tr("OR Gate: Any input occurring causes output");
        case SymbolType::GateNOT:
            return tr("NOT Gate: Inverts the input condition");
        case SymbolType::GateXOR:
            return tr("XOR Gate: Exactly one input causes output");
        case SymbolType::GateNAND:
            return tr("NAND Gate: NOT AND operation");
        case SymbolType::GateNOR:
            return tr("NOR Gate: NOT OR operation");
        case SymbolType::GatePriorityAND:
            return tr("Priority AND: Inputs must occur in specific order");
        case SymbolType::GateInhibit:
            return tr("Inhibit Gate: Output occurs only if condition is met");
        case SymbolType::GateSequence:
            return tr("Sequence Enforcing: Inputs must occur in sequence");
        default:
            return QString();
    }
}

void SymbolLibraryItem::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragStartPosition = event->pos();
    }
    QWidget::mousePressEvent(event);
}

void SymbolLibraryItem::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() & Qt::LeftButton)) {
        return;
    }
    
    if ((event->pos() - m_dragStartPosition).manhattanLength() < QApplication::startDragDistance()) {
        return;
    }
    
    // 开始拖拽操作
    QDrag *drag = new QDrag(this);
    QMimeData *mimeData = new QMimeData();
    
    // 设置MIME数据
    QByteArray data;
    QDataStream stream(&data, QIODevice::WriteOnly);
    
    // 写入符号类型信息
    stream << static_cast<int>(m_symbolType);
    stream << m_displayName;
    stream << isEventSymbol();
    
    if (isEventSymbol()) {
        stream << static_cast<int>(eventType());
    } else {
        stream << static_cast<int>(gateType());
    }
    
    mimeData->setData("application/x-fta-symbol", data);
    drag->setMimeData(mimeData);
    
    // 创建拖拽图标
    QPixmap pixmap(size());
    render(&pixmap);
    drag->setPixmap(pixmap);
    drag->setHotSpot(m_dragStartPosition);
    
    // 执行拖拽
    drag->exec(Qt::CopyAction);
}

void SymbolLibraryItem::enterEvent(QEnterEvent *event)
{
    Q_UNUSED(event)
    m_isHovered = true;
    update();
}

void SymbolLibraryItem::leaveEvent(QEvent *event)
{
    Q_UNUSED(event)
    m_isHovered = false;
    update();
}
