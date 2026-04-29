#ifndef CONNECTIONGRAPHICSITEM_H
#define CONNECTIONGRAPHICSITEM_H

#include <QGraphicsItem>
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QWidget>
#include <QPen>
#include <QBrush>

#include "event.h"
#include "eventgraphicsitem.h"
#include <QSharedPointer>
#include <QPainterPath>

/**
 * @brief 连接线图形项类
 * 
 * 该类实现了FTA树中事件节点之间连接线的图形表示，主要功能包括：
 * - 绘制父事件到子事件的连接线
 * - 支持不同的连接样式（直线、折线、贝塞尔曲线）
 * - 根据门类型显示不同的连接线样式
 * - 自动跟随节点位置变化
 * - 显示连接的起点和终点标记
 */
class ConnectionGraphicsItem : public QGraphicsItem
{
public:
    /**
     * @brief 图形项类型枚举
     */
    enum { Type = UserType + 2 };

    /**
     * @brief 连接线类型枚举
     */
    enum class ConnectionStyle {
        StraightLine,   ///< 直线连接
        Orthogonal,     ///< 正交折线
        BezierCurve     ///< 贝塞尔曲线
    };

    /**
     * @brief 构造函数
     * @param parentItem 父事件图形项
     * @param childItem 子事件图形项
     * @param parent 父图形项指针
     */
    explicit ConnectionGraphicsItem(EventGraphicsItem *parentItem, 
                                    EventGraphicsItem *childItem,
                                    QGraphicsItem *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~ConnectionGraphicsItem();

    /**
     * @brief 获取图形项类型
     * @return 类型值
     */
    int type() const override { return Type; }

    /**
     * @brief 获取父事件图形项
     * @return 父事件图形项指针
     */
    EventGraphicsItem* parentItem() const { return m_parentItem; }
    
    /**
     * @brief 获取子事件图形项
     * @return 子事件图形项指针
     */
    EventGraphicsItem* childItem() const { return m_childItem; }
    
    /**
     * @brief 获取父事件ID
     * @return 事件ID字符串
     */
    QString parentEventId() const { return m_parentItem ? m_parentItem->eventId() : QString(); }
    
    /**
     * @brief 获取子事件ID
     * @return 事件ID字符串
     */
    QString childEventId() const { return m_childItem ? m_childItem->eventId() : QString(); }

    /**
     * @brief 设置连接样式
     * @param style 连接样式
     */
    void setConnectionStyle(ConnectionStyle style) { m_connectionStyle = style; update(); }
    
    /**
     * @brief 获取连接样式
     * @return 连接样式
     */
    ConnectionStyle connectionStyle() const { return m_connectionStyle; }

    /**
     * @brief 获取连接线的边界矩形
     * @return 边界矩形
     */
    QRectF boundingRect() const override;
    
    /**
     * @brief 获取连接线的形状
     * @return 形状路径
     */
    QPainterPath shape() const override;
    
    /**
     * @brief 绘制连接线
     * @param painter 画家对象
     * @param option 样式选项
     * @param widget 窗口部件
     */
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

    /**
     * @brief 更新连接线位置
     * 
     * 当节点位置变化时调用此方法更新连接线
     */
    void updatePosition();

protected:
    /**
     * @brief 处理项变化事件
     * @param change 变化类型
     * @param value 变化值
     * @return 处理后的值
     */
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;

private:
    /**
     * @brief 计算连接点
     * 
     * 计算父节点底部中点和子节点顶部中点的坐标
     */
    void calculateConnectionPoints();
    
    /**
     * @brief 创建直线连接路径
     * @return 路径对象
     */
    QPainterPath createStraightLinePath() const;
    
    /**
     * @brief 创建正交折线连接路径
     * @return 路径对象
     */
    QPainterPath createOrthogonalPath() const;
    
    /**
     * @brief 创建贝塞尔曲线连接路径
     * @return 路径对象
     */
    QPainterPath createBezierPath() const;
    
    /**
     * @brief 绘制箭头
     * @param painter 画家对象
     * @param startPoint 起点
     * @param endPoint 终点
     */
    void drawArrow(QPainter *painter, const QPointF &startPoint, const QPointF &endPoint) const;

    EventGraphicsItem *m_parentItem;    ///< 父事件图形项
    EventGraphicsItem *m_childItem;     ///< 子事件图形项
    
    // 连接点坐标
    QPointF m_startPoint;               ///< 起点（父节点底部）
    QPointF m_endPoint;                 ///< 终点（子节点顶部）
    
    // 外观配置
    ConnectionStyle m_connectionStyle;  ///< 连接样式
    QPen m_defaultPen;                   ///< 默认画笔
    QPen m_selectedPen;                  ///< 选中状态画笔
    QBrush m_arrowBrush;                 ///< 箭头画刷
    
    // 缓存路径（提高性能）
    mutable QPainterPath m_cachedPath;  ///< 缓存的路径
    mutable bool m_pathDirty;            ///< 路径是否需要更新
};

#endif // CONNECTIONGRAPHICSITEM_H