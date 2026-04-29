#ifndef EVENTGRAPHICSITEM_H
#define EVENTGRAPHICSITEM_H

#include <QObject>
#include <QGraphicsItem>
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QWidget>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsSceneContextMenuEvent>
#include <QMenu>
#include <QAction>
#include <QCursor>

#include "event.h"
#include <QSharedPointer>
#include <QPen>
#include <QBrush>
#include <QFont>

/**
 * @brief 连接点类型枚举
 * 
 * 定义节点上的连接点位置
 */
enum class ConnectionPointType {
    Top,        // 顶部连接点
    Bottom,     // 底部连接点
    Left,        // 左侧连接点
    Right        // 右侧连接点
};

/**
 * @brief 事件图形项类
 * 
 * 该类实现了FTA树中事件节点的图形表示，主要功能包括：
 * - 根据事件类型绘制不同形状的节点
 * - 显示事件名称和图标
 * - 支持鼠标交互（选择、移动、双击编辑）
 * - 支持右键菜单操作
 * - 提供连接点用于创建连线
 * - 与事件数据模型同步
 * 
 * 不同事件类型的视觉表示：
 * - 顶部事件(TopEvent): 圆角矩形，浅红色
 * - 中间事件(IntermediateEvent): 矩形，浅蓝色
 * - 基本事件(BasicEvent): 圆形，浅绿色
 * - 未展开事件(UndevelopedEvent): 菱形，浅黄色
 * 
 * 逻辑门类型的视觉表示：
 * - AND门: D形
 * - OR门: 月牙形
 * - NOT门: 三角形
 * - 其他门: 特殊形状
 */
class EventGraphicsItem : public QObject, public QGraphicsItem
{
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)

public:
    /**
     * @brief 图形项类型枚举
     * 
     * 用于qgraphicsitem_cast进行类型安全的向下转换
     */
    enum { Type = UserType + 1 };

    /**
     * @brief 构造函数
     * @param event 事件对象的共享指针
     * @param parent 父图形项指针
     */
    explicit EventGraphicsItem(QSharedPointer<Event> event, QGraphicsItem *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~EventGraphicsItem();

    /**
     * @brief 获取图形项类型
     * @return 类型值
     */
    int type() const override { return Type; }

    /**
     * @brief 获取绑定的事件对象
     * @return 事件对象的共享指针
     */
    QSharedPointer<Event> event() const { return m_event; }
    
    /**
     * @brief 获取事件ID
     * @return 事件ID字符串
     */
    QString eventId() const { return m_event ? m_event->id() : QString(); }
    
    /**
     * @brief 获取节点宽度
     * @return 节点宽度
     */
    qreal nodeWidth() const { return m_nodeWidth; }
    
    /**
     * @brief 获取节点高度
     * @return 节点高度
     */
    qreal nodeHeight() const { return m_nodeHeight; }

    /**
     * @brief 获取指定连接点的位置（场景坐标）
     * @param pointType 连接点类型
     * @return 连接点位置
     */
    QPointF getConnectionPoint(ConnectionPointType pointType) const;
    
    /**
     * @brief 获取最近的连接点位置
     * @param scenePos 场景位置
     * @return 最近的连接点位置
     */
    QPointF getNearestConnectionPoint(const QPointF &scenePos) const;
    
    /**
     * @brief 检查指定位置是否在连接点上
     * @param scenePos 场景位置
     * @param pointType 输出：连接点类型
     * @return 如果在连接点上返回true
     */
    bool isOnConnectionPoint(const QPointF &scenePos, ConnectionPointType &pointType) const;

    /**
     * @brief 更新图形项显示
     * 
     * 当事件数据变化时调用此方法更新图形显示
     */
    void updateDisplay();

    /**
     * @brief 获取事件节点的边界矩形
     * @return 边界矩形
     */
    QRectF boundingRect() const override;
    
    /**
     * @brief 获取事件节点的形状
     * @return 形状路径
     */
    QPainterPath shape() const override;
    
    /**
     * @brief 绘制事件节点
     * @param painter 画家对象
     * @param option 样式选项
     * @param widget 窗口部件
     */
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget = nullptr) override;

signals:
    /**
     * @brief 事件节点被双击的信号
     * @param eventId 事件ID
     */
    void doubleClicked(const QString &eventId);
    
    /**
     * @brief 请求删除事件的信号
     * @param eventId 事件ID
     */
    void deleteRequested(const QString &eventId);
    
    /**
     * @brief 请求编辑事件的信号
     * @param eventId 事件ID
     */
    void editRequested(const QString &eventId);
    
    /**
     * @brief 位置变化的信号
     * @param eventId 事件ID
     */
    void positionChanged(const QString &eventId);
    
    /**
     * @brief 开始连接的信号
     * @param eventId 事件ID
     * @param startPos 起始位置
     */
    void startConnection(const QString &eventId, const QPointF &startPos);

protected:
    /**
     * @brief 处理鼠标按下事件
     * @param event 鼠标事件
     */
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    
    /**
     * @brief 处理鼠标移动事件
     * @param event 鼠标事件
     */
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    
    /**
     * @brief 处理鼠标释放事件
     * @param event 鼠标事件
     */
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
    
    /**
     * @brief 处理鼠标双击事件
     * @param event 鼠标事件
     */
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override;
    
    /**
     * @brief 处理上下文菜单事件
     * @param event 上下文菜单事件
     */
    void contextMenuEvent(QGraphicsSceneContextMenuEvent *event) override;
    
    /**
     * @brief 处理项变化事件
     * @param change 变化类型
     * @param value 变化值
     * @return 处理后的值
     */
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;
    
    /**
     * @brief 处理悬停进入事件
     * @param event 悬停事件
     */
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    
    /**
     * @brief 处理悬停离开事件
     * @param event 悬停事件
     */
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;
    
    /**
     * @brief 处理悬停移动事件
     * @param event 悬停事件
     */
    void hoverMoveEvent(QGraphicsSceneHoverEvent *event) override;

private:
    /**
     * @brief 根据事件类型获取节点形状
     * @return 形状路径
     */
    QPainterPath getNodeShape() const;
    
    /**
     * @brief 获取逻辑门形状
     * @return 形状路径
     */
    QPainterPath getGateShape() const;
    
    /**
     * @brief 检查是否是逻辑门节点
     * @return 是否是逻辑门节点
     */
    bool isGateNode() const;
    
    /**
     * @brief 根据门类型获取形状路径
     * @param gateType 门类型
     * @return 形状路径
     */
    QPainterPath getGateShapePath(GateType gateType) const;
    
    /**
     * @brief 绘制逻辑门符号
     * @param painter 画家对象
     */
    void drawGateSymbol(QPainter *painter) const;
    
    /**
     * @brief 检查场景是否处于连接模式
     * @return 是否处于连接模式
     */
    bool isSceneInConnectingMode() const;
    
    /**
     * @brief 初始化右键菜单
     */
    void initContextMenu();
    
    /**
     * @brief 绘制连接点
     * @param painter 画家对象
     * @param pointType 连接点类型
     * @param isHighlighted 是否高亮
     */
    void drawConnectionPoint(QPainter *painter, ConnectionPointType pointType, bool isHighlighted = false);
    
    /**
     * @brief 获取连接点的本地坐标
     * @param pointType 连接点类型
     * @return 本地坐标
     */
    QPointF getConnectionPointLocal(ConnectionPointType pointType) const;
    
    /**
     * @brief 计算文本的最佳字体大小
     * @param text 文本内容
     * @param maxWidth 最大宽度
     * @return 最佳字体大小
     */
    int calculateFontSize(const QString &text, qreal maxWidth) const;
    
    /**
     * @brief 获取门类型的显示符号
     * @return 符号字符串
     */
    QString getGateSymbol() const;

    QSharedPointer<Event> m_event;  ///< 绑定的事件对象
    
    // 外观配置
    qreal m_nodeWidth;              ///< 节点宽度
    qreal m_nodeHeight;             ///< 节点高度
    QPen m_defaultPen;              ///< 默认画笔
    QPen m_selectedPen;             ///< 选中状态画笔
    QBrush m_defaultBrush;          ///< 默认画刷
    QBrush m_selectedBrush;         ///< 选中状态画刷
    QFont m_textFont;                ///< 文本字体
    
    // 连接点配置
    qreal m_connectionPointSize;     ///< 连接点大小
    QPen m_connectionPointPen;     ///< 连接点画笔
    QBrush m_connectionPointBrush;   ///< 连接点画刷
    QBrush m_connectionPointHighlightBrush; ///< 高亮连接点画刷
    
    // 右键菜单
    QMenu *m_contextMenu;           ///< 右键菜单
    QAction *m_editAction;           ///< 编辑动作
    QAction *m_deleteAction;         ///< 删除动作
    QAction *m_connectAction;        ///< 连接动作
    
    // 交互状态
    bool m_isMoving;                 ///< 是否正在移动
    QPointF m_oldPosition;           ///< 移动前的位置
    ConnectionPointType m_hoveredConnectionPoint; ///< 悬停的连接点
    bool m_isConnectingMode;          ///< 是否处于连接模式
};

#endif // EVENTGRAPHICSITEM_H
