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

#include "event.h"
#include <QSharedPointer>
#include <QPen>
#include <QBrush>
#include <QFont>

/**
 * @brief 事件图形项类
 * 
 * 该类实现了FTA树中事件节点的图形表示，主要功能包括：
 * - 根据事件类型绘制不同形状的节点
 * - 显示事件名称和图标
 * - 支持鼠标交互（选择、移动、双击编辑）
 * - 支持右键菜单操作
 * - 与事件数据模型同步
 * 
 * 不同事件类型的视觉表示：
 * - 顶部事件(TopEvent): 矩形，带特殊边框
 * - 中间事件(IntermediateEvent): 矩形，标准样式
 * - 基本事件(BasicEvent): 圆形
 * - 未展开事件(UndevelopedEvent): 菱形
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

private:
    /**
     * @brief 根据事件类型获取节点形状
     * @return 形状路径
     */
    QPainterPath getNodeShape() const;
    
    /**
     * @brief 初始化右键菜单
     */
    void initContextMenu();
    
    /**
     * @brief 计算文本的最佳字体大小
     * @param text 文本内容
     * @param maxWidth 最大宽度
     * @return 最佳字体大小
     */
    int calculateFontSize(const QString &text, qreal maxWidth) const;

    QSharedPointer<Event> m_event;  ///< 绑定的事件对象
    
    // 外观配置
    qreal m_nodeWidth;              ///< 节点宽度
    qreal m_nodeHeight;             ///< 节点高度
    QPen m_defaultPen;              ///< 默认画笔
    QPen m_selectedPen;             ///< 选中状态画笔
    QBrush m_defaultBrush;          ///< 默认画刷
    QBrush m_selectedBrush;         ///< 选中状态画刷
    QFont m_textFont;                ///< 文本字体
    
    // 右键菜单
    QMenu *m_contextMenu;           ///< 右键菜单
    QAction *m_editAction;           ///< 编辑动作
    QAction *m_deleteAction;         ///< 删除动作
    
    // 交互状态
    bool m_isMoving;                 ///< 是否正在移动
    QPointF m_oldPosition;           ///< 移动前的位置
};

#endif // EVENTGRAPHICSITEM_H