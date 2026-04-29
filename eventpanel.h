#ifndef EVENTPANEL_H
#define EVENTPANEL_H

#include <QWidget>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QMenu>
#include <QAction>
#include <QContextMenuEvent>

#include "event.h"
#include "project.h"
#include <QSharedPointer>

/**
 * @brief 事件面板类
 * 
 * 该类实现了FTA项目中的事件管理面板，主要功能包括：
 * - 显示所有事件的树形视图
 * - 支持按事件类型分组显示
 * - 提供添加、删除、编辑事件的操作按钮
 * - 支持右键菜单操作
 * - 与中央画布同步选择
 */
class EventPanel : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    explicit EventPanel(QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~EventPanel();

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
     * @brief 刷新事件列表显示
     */
    void refreshEvents();

signals:
    /**
     * @brief 事件被选中的信号
     * @param eventId 选中的事件ID
     */
    void eventSelected(const QString &eventId);
    
    /**
     * @brief 请求添加事件的信号
     * @param type 事件类型
     */
    void addEventRequested(EventType type);
    
    /**
     * @brief 请求删除事件的信号
     * @param eventId 要删除的事件ID
     */
    void deleteEventRequested(const QString &eventId);
    
    /**
     * @brief 请求编辑事件的信号
     * @param eventId 要编辑的事件ID
     */
    void editEventRequested(const QString &eventId);

private slots:
    /**
     * @brief 处理树形视图项点击
     * @param item 点击的项
     * @param column 列号
     */
    void onItemClicked(QTreeWidgetItem *item, int column);
    
    /**
     * @brief 处理树形视图项双击
     * @param item 双击的项
     * @param column 列号
     */
    void onItemDoubleClicked(QTreeWidgetItem *item, int column);
    
    /**
     * @brief 处理添加事件按钮点击
     */
    void onAddEventClicked();
    
    /**
     * @brief 处理删除事件按钮点击
     */
    void onDeleteEventClicked();
    
    /**
     * @brief 处理编辑事件按钮点击
     */
    void onEditEventClicked();
    
    /**
     * @brief 处理添加顶部事件菜单项
     */
    void onAddTopEvent();
    
    /**
     * @brief 处理添加中间事件菜单项
     */
    void onAddIntermediateEvent();
    
    /**
     * @brief 处理添加基本事件菜单项
     */
    void onAddBasicEvent();
    
    /**
     * @brief 处理添加未展开事件菜单项
     */
    void onAddUndevelopedEvent();
    
    /**
     * @brief 处理树形视图选择变化
     */
    void onSelectionChanged();

protected:
    /**
     * @brief 重写上下文菜单事件
     * @param event 上下文菜单事件
     */
    void contextMenuEvent(QContextMenuEvent *event) override;

private:
    /**
     * @brief 创建UI界面
     */
    void createUi();
    
    /**
     * @brief 创建树形视图
     */
    void createTreeWidget();
    
    /**
     * @brief 创建操作按钮
     */
    void createButtons();
    
    /**
     * @brief 创建右键菜单
     */
    void createContextMenu();
    
    /**
     * @brief 连接信号和槽
     */
    void connectSignalsAndSlots();
    
    /**
     * @brief 添加事件到树形视图
     * @param event 事件对象的共享指针
     */
    void addEventToTree(const QSharedPointer<Event> &event);
    
    /**
     * @brief 获取事件类型对应的父项
     * @param type 事件类型
     * @return 树形视图项指针
     */
    QTreeWidgetItem* getParentItemForType(EventType type);
    
    /**
     * @brief 获取事件类型的显示名称
     * @param type 事件类型
     * @return 显示名称字符串
     */
    QString getEventTypeName(EventType type) const;
    
    /**
     * @brief 获取事件类型的图标
     * @param type 事件类型
     * @return 图标文本（用于简单显示）
     */
    QString getEventTypeIcon(EventType type) const;
    
    /**
     * @brief 更新按钮状态
     */
    void updateButtonStates();
    
    /**
     * @brief 获取当前选中的事件ID
     * @return 事件ID字符串，如果未选中则返回空
     */
    QString getSelectedEventId() const;

    QSharedPointer<Project> m_project;  ///< 当前项目指针
    
    // UI组件
    QTreeWidget *m_eventTree;           ///< 事件树形视图
    QPushButton *m_addButton;           ///< 添加按钮
    QPushButton *m_deleteButton;        ///< 删除按钮
    QPushButton *m_editButton;          ///< 编辑按钮
    
    // 树形视图的分类项
    QTreeWidgetItem *m_topEventItem;      ///< 顶部事件分类项
    QTreeWidgetItem *m_intermediateItem;  ///< 中间事件分类项
    QTreeWidgetItem *m_basicItem;         ///< 基本事件分类项
    QTreeWidgetItem *m_undevelopedItem;   ///< 未展开事件分类项
    QTreeWidgetItem *m_otherItem;         ///< 其他事件分类项
    
    // 右键菜单
    QMenu *m_contextMenu;                ///< 右键菜单
    QMenu *m_addEventMenu;                ///< 添加事件子菜单
    QAction *m_addTopEventAction;         ///< 添加顶部事件
    QAction *m_addIntermediateEventAction;///< 添加中间事件
    QAction *m_addBasicEventAction;       ///< 添加基本事件
    QAction *m_addUndevelopedEventAction; ///< 添加未展开事件
    QAction *m_deleteEventAction;         ///< 删除事件
    QAction *m_editEventAction;           ///< 编辑事件
};

#endif // EVENTPANEL_H