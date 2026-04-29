#include "connectiongraphicsitem.h"
#include <QApplication>
#include <QGraphicsScene>
#include <QPainterPath>
#include <QtMath>

ConnectionGraphicsItem::ConnectionGraphicsItem(EventGraphicsItem *parentItem,
                                                EventGraphicsItem *childItem,
                                                QGraphicsItem *parent)
    : QGraphicsItem(parent)
    , m_parentItem(parentItem)
    , m_childItem(childItem)
    , m_connectionStyle(ConnectionStyle::Orthogonal)
    , m_pathDirty(true)
{
    // 设置项标志
    setFlag(ItemIsSelectable, true);
    setFlag(ItemSendsGeometryChanges, true);
    
    // 设置Z值（在事件节点下方）
    setZValue(5.0);
    
    // 初始化外观配置
    m_defaultPen = QPen(Qt::darkGray, 2);
    m_selectedPen = QPen(Qt::blue, 2);
    m_arrowBrush = QBrush(Qt::darkGray);
    
    // 计算初始连接点
    calculateConnectionPoints();
}

ConnectionGraphicsItem::~ConnectionGraphicsItem()
{
}

QRectF ConnectionGraphicsItem::boundingRect() const
{
    // 计算包含起点和终点的矩形，并添加一些边距
    qreal left = qMin(m_startPoint.x(), m_endPoint.x()) - 20;
    qreal top = qMin(m_startPoint.y(), m_endPoint.y()) - 20;
    qreal right = qMax(m_startPoint.x(), m_endPoint.x()) + 20;
    qreal bottom = qMax(m_startPoint.y(), m_endPoint.y()) + 20;
    
    return QRectF(left, top, right - left, bottom - top);
}

QPainterPath ConnectionGraphicsItem::shape() const
{
    if (m_pathDirty || m_cachedPath.isEmpty()) {
        // 根据连接样式创建路径
        switch (m_connectionStyle) {
            case ConnectionStyle::StraightLine:
                m_cachedPath = createStraightLinePath();
                break;
            case ConnectionStyle::Orthogonal:
                m_cachedPath = createOrthogonalPath();
                break;
            case ConnectionStyle::BezierCurve:
                m_cachedPath = createBezierPath();
                break;
        }
        m_pathDirty = false;
    }
    
    return m_cachedPath;
}

void ConnectionGraphicsItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)
    
    if (!m_parentItem || !m_childItem) {
        return;
    }
    
    // 保存画家状态
    painter->save();
    
    // 设置抗锯齿
    painter->setRenderHint(QPainter::Antialiasing);
    
    // 选择画笔
    QPen pen = isSelected() ? m_selectedPen : m_defaultPen;
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);
    
    // 绘制连接线
    QPainterPath path = shape();
    painter->drawPath(path);
    
    // 绘制箭头
    // 找到路径上靠近终点的点来绘制箭头
    if (path.elementCount() > 0) {
        // 获取路径上的点用于计算箭头方向
        QPointF arrowStart;
        QPointF arrowEnd = m_endPoint;
        
        // 根据连接样式确定箭头起点
        switch (m_connectionStyle) {
            case ConnectionStyle::StraightLine:
                arrowStart = m_startPoint;
                break;
            case ConnectionStyle::Orthogonal:
                // 对于正交线，箭头从终点正上方开始
                arrowStart = QPointF(m_endPoint.x(), m_endPoint.y() - 20);
                break;
            case ConnectionStyle::BezierCurve:
                arrowStart = m_startPoint;
                break;
        }
        
        drawArrow(painter, arrowStart, arrowEnd);
    }
    
    // 恢复画家状态
    painter->restore();
}

void ConnectionGraphicsItem::updatePosition()
{
    calculateConnectionPoints();
    m_pathDirty = true;
    update();
}

QVariant ConnectionGraphicsItem::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemSceneChange) {
        // 当项添加到场景或从场景移除时
        if (!value.value<QGraphicsScene*>()) {
            // 从场景移除，清理引用
        }
    }
    
    return QGraphicsItem::itemChange(change, value);
}

void ConnectionGraphicsItem::calculateConnectionPoints()
{
    if (!m_parentItem || !m_childItem) {
        return;
    }
    
    // 获取父节点和子节点的位置
    QPointF parentPos = m_parentItem->pos();
    QPointF childPos = m_childItem->pos();
    
    // 假设节点宽度和高度
    qreal nodeWidth = 120.0;
    qreal nodeHeight = 60.0;
    
    // 计算连接点：
    // - 父节点底部中心 -> 子节点顶部中心
    m_startPoint = QPointF(parentPos.x(), parentPos.y() + nodeHeight/2);
    m_endPoint = QPointF(childPos.x(), childPos.y() - nodeHeight/2);
    
    // 标记路径需要更新
    m_pathDirty = true;
}

QPainterPath ConnectionGraphicsItem::createStraightLinePath() const
{
    QPainterPath path;
    path.moveTo(m_startPoint);
    path.lineTo(m_endPoint);
    return path;
}

QPainterPath ConnectionGraphicsItem::createOrthogonalPath() const
{
    QPainterPath path;
    
    // 计算中点Y坐标
    qreal midY = (m_startPoint.y() + m_endPoint.y()) / 2;
    
    // 绘制正交折线
    path.moveTo(m_startPoint);
    
    // 如果起点和终点X坐标不同，先画水平线
    if (!qFuzzyCompare(m_startPoint.x(), m_endPoint.x())) {
        // 向下到中点
        path.lineTo(m_startPoint.x(), midY);
        // 水平移动
        path.lineTo(m_endPoint.x(), midY);
    }
    
    // 向下到终点
    path.lineTo(m_endPoint);
    
    return path;
}

QPainterPath ConnectionGraphicsItem::createBezierPath() const
{
    QPainterPath path;
    path.moveTo(m_startPoint);
    
    // 计算控制点
    qreal controlOffset = qAbs(m_endPoint.y() - m_startPoint.y()) / 3;
    
    QPointF c1(m_startPoint.x(), m_startPoint.y() + controlOffset);
    QPointF c2(m_endPoint.x(), m_endPoint.y() - controlOffset);
    
    path.cubicTo(c1, c2, m_endPoint);
    
    return path;
}

void ConnectionGraphicsItem::drawArrow(QPainter *painter, const QPointF &startPoint, const QPointF &endPoint) const
{
    // 计算箭头方向
    qreal dx = endPoint.x() - startPoint.x();
    qreal dy = endPoint.y() - startPoint.y();
    
    // 如果起点和终点相同，不绘制箭头
    if (qFuzzyCompare(dx, 0.0) && qFuzzyCompare(dy, 0.0)) {
        return;
    }
    
    // 计算角度
    qreal angle = qAtan2(dy, dx);
    
    // 箭头大小
    qreal arrowSize = 10.0;
    
    // 计算箭头的三个点
    QPointF arrowP1 = endPoint - QPointF(
        arrowSize * qCos(angle - M_PI/6),
        arrowSize * qSin(angle - M_PI/6)
    );
    
    QPointF arrowP2 = endPoint - QPointF(
        arrowSize * qCos(angle + M_PI/6),
        arrowSize * qSin(angle + M_PI/6)
    );
    
    // 创建箭头多边形
    QPolygonF arrowHead;
    arrowHead << endPoint << arrowP1 << arrowP2;
    
    // 绘制箭头
    painter->setBrush(m_arrowBrush);
    painter->drawPolygon(arrowHead);
}