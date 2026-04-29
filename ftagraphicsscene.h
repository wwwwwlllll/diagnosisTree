#ifndef FTAGRAPHICSSCENE_H
#define FTAGRAPHICSSCENE_H

#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsSceneContextMenuEvent>
#include <QMenu>
#include <QAction>
#include <QMap>
#include <QList>
#include <QPointF>

#include "event.h"
#include "eventgraphicsitem.h"
#include "connectiongraphicsitem.h"
#include "project.h"
#include <QSharedPointer>

/**
 * @brief FTA图形场景类
 * 
 * 该类实现了FTA树图形化编辑的场景管理，主要功能包括：
 * - 管理事件节点图形项
 * - 管理连接线图形项
 * - 处理用户交互（选择、移动、连接等）
 * - 提供右键菜单操作
 * - 与项目数据模型同步
 * 
 * 场景是Qt Graphics View框架的核心组件，负责管理所有图形项。
 */
class FTAGraphicsScene : public QGraphicsScene
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父对象指针
     */
    explicit FTAGraphicsScene(QObject *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~FTAGraphicsScene();

    /**
     * @brief 设置当前项目
     * @param project 项目对象的共享指针
     */
    void setProject(const QSharedPointer<Project> &project);
    
    /**
     * @brief 清除当前项目
     */
    void clearProject();
    
    /**
     * @brief 刷新场景显示
     * 
     * 从项目数据模型重新创建所有图形项
     */
    void refreshScene();

    /**
     * @brief 添加事件节点到场景
     * @param event 事件对象的共享指针
     * @return 事件图形项指针
     */
    EventGraphicsItem* addEventItem(QSharedPointer<Event> event);
    
    /**
     * @brief 从场景移除事件节点
     * @param eventId 事件ID
     */
    void removeEventItem(const QString &eventId);
    
    /**
     * @brief 获取指定事件的图形项
     * @param eventId 事件ID
     * @return 事件图形项指针，不存在则返回nullptr
     */
    EventGraphicsItem* eventItem(const QString &eventId) const;
    
    /**
     * @brief 获取当前选中的事件ID
     * @return 事件ID字符串，如果未选中则返回空
     */
    QString selectedEventId() const;

    /**
     * @brief 开始连接操作
     * @param parentEventId 父事件ID
     */
    void startConnection(const QString &parentEventId);
    
    /**
     * @brief 结束连接操作
     */
    void endConnection();
    
    /**
     * @brief 取消连接操作
     */
    void cancelConnection();

signals:
    /**
     * @brief 事件被选中的信号
     * @param eventId 事件ID
     */
    void eventSelected(const QString &eventId);
    
    /**
     * @brief 事件被双击的信号
     * @param eventId 事件ID
     */
    void eventDoubleClicked(const QString &eventId);
    
    /**
     * @brief 请求添加事件的信号
     * @param position 点击位置
     */
    void addEventRequested(const QPointF &position);
    
    /**
     * @brief 请求删除事件的信号
     * @param eventId 事件ID
     */
    void deleteEventRequested(const QString &eventId);
    
    /**
     * @brief 请求编辑事件的信号
     * @param eventId 事件ID
     */
    void editEventRequested(const QString &eventId);
    
    /**
     * @brief 连接已创建的信号
     * @param parentEventId 父事件ID
     * @param childEventId 子事件ID
     */
    void connectionCreated(const QString &parentEventId, const QString &childEventId);
    
    /**
     * @brief 场景已修改的信号
     */
    void sceneModified();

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
     * @brief 处理上下文菜单事件
     * @param event 上下文菜单事件
     */
    void contextMenuEvent(QGraphicsSceneContextMenuEvent *event) override;
    
    /**
     * @brief 处理选择变化事件
     */
    void selectionChanged() override;

private slots:
    /**
     * @brief 处理事件图形项双击
     * @param eventId 事件ID
     */
    void onEventItemDoubleClicked(const QString &eventId);
    
    /**
     * @brief 处理事件图形项删除请求
     * @param eventId 事件ID
     */
    void onEventItemDeleteRequested(const QString &eventId);
    
    /**
     * @brief 处理事件图形项编辑请求
     * @param eventId 事件ID
     */
    void onEventItemEditRequested(const QString &eventId);
    
    /**
     * @brief 处理添加顶部事件
     */
    void onAddTopEvent();
    
    /**
     * @brief 处理添加中间事件
     */
    void onAddIntermediateEvent();
    
    /**
     * @brief 处理添加基本事件
     */
    void onAddBasicEvent();
    
    /**
     * @brief 处理添加未展开事件
     */
    void onAddUndevelopedEvent();
    
    /**
     * @brief 处理删除选中事件
     */
    void onDeleteSelected();
    
    /**
     * @brief 处理编辑选中事件
     */
    void onEditSelected();
    
    /**
     * @brief 处理连接事件
     */
    void onConnectEvents();
    
    /**
     * @brief 处理断开连接
     */
    void onDisconnectEvents();

private:
    /**
     * @brief 初始化右键菜单
     */
    void initContextMenu();
    
    /**
     * @brief 创建所有连接线
     */
    void createAllConnections();
    
    /**
     * @brief 创建指定事件的连接线
     * @param event 事件对象的共享指针
     */
    void createConnectionsForEvent(QSharedPointer<Event> event);
    
    /**
     * @brief 更新连接线显示
     */
    void updateConnections();

    QSharedPointer<Project> m_project;          ///< 当前项目指针
    
    // 图形项管理
    QMap<QString, EventGraphicsItem*> m_eventItems;  ///< 事件图形项映射
    QList<ConnectionGraphicsItem*> m_connectionItems; ///< 连接线图形项列表
    
    // 右键菜单
    QMenu *m_contextMenu;                     ///< 右键菜单
    QMenu *m_addEventMenu;                     ///< 添加事件子菜单
    QAction *m_addTopEventAction;              ///< 添加顶部事件
    QAction *m_addIntermediateEventAction;     ///< 添加中间事件
    QAction *m_addBasicEventAction;            ///< 添加基本事件
    QAction *m_addUndevelopedEventAction;      ///< 添加未展开事件
    QAction *m_deleteAction;                    ///< 删除动作
    QAction *m_editAction;                      ///< 编辑动作
    QAction *m_connectAction;                   ///< 连接动作
    QAction *m_disconnectAction;                ///< 断开连接动作
    
    // 连接操作状态
    bool m_isConnecting;                        ///< 是否正在连接
    QString m_connectingParentId;               ///< 正在连接的父事件ID
    QPointF m_connectionStartPos;               ///< 连接起点位置
    QGraphicsLineItem *m_tempConnectionLine;    ///< 临时连接线
    
    // 上下文菜单点击位置
    QPointF m_contextMenuPos;                   ///< 右键菜单点击位置
};

#endif // FTAGRAPHICSSCENE_H