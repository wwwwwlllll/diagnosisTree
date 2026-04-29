#ifndef MAINWORKSPACE_H
#define MAINWORKSPACE_H

#include <QWidget>
#include <QSplitter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QToolBar>
#include <QAction>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QSlider>

#include "symbollibrarypanel.h"
#include "propertypanel.h"
#include "ftagraphicsscene.h"
#include "ftagraphicsview.h"
#include "project.h"
#include "event.h"
#include <QSharedPointer>
#include <QUuid>

/**
 * @brief 主工作区类
 * 
 * 该类是FTA树编辑器的核心工作区，整合了以下组件：
 * - 左侧符号库面板（SymbolLibraryPanel）：提供可拖拽的FTA符号
 * - 中央FTA图形编辑视图（FTAGraphicsView）：支持缩放、平移、拖放
 * - 右侧属性编辑面板（PropertyPanel）：编辑选中对象的属性
 * - 顶部工具栏（提供缩放、操作按钮等）
 * 
 * 主要功能：
 * - 协调各组件之间的通信
 * - 处理事件的添加、删除、编辑操作
 * - 管理事件之间的连接关系
 * - 提供场景级别的操作（缩放、适应视图等）
 * - 与项目数据模型同步
 * 
 * 操作说明：
 * - 拖拽符号：从左侧符号库拖拽到画布添加事件
 * - 创建连线：点击节点的连接点并拖拽到另一个节点
 * - 缩放：按住Ctrl键 + 滚轮
 * - 平移：左键拖拽空白区域 / 中键拖拽 / 右键拖拽
 */
class MainWorkspace : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    explicit MainWorkspace(QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~MainWorkspace();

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
     * @brief 刷新所有组件显示
     */
    void refreshAll();

signals:
    /**
     * @brief 工作区已修改的信号
     * 
     * 当用户进行任何修改操作时发出此信号
     */
    void workspaceModified();

private slots:
    // 符号库面板信号处理（如果需要）
    
    // 图形场景信号处理
    void onSceneEventSelected(const QString &eventId);
    void onSceneEventDoubleClicked(const QString &eventId);
    void onSceneAddEventRequested(const QPointF &position, EventType eventType, GateType gateType);
    void onSceneDeleteEventRequested(const QString &eventId);
    void onSceneEditEventRequested(const QString &eventId);
    void onSceneConnectionCreated(const QString &parentId, const QString &childId);
    void onSceneStartConnection(const QString &parentId, const QPointF &startPos);
    void onSceneModified();

    // 属性面板信号处理
    void onPropertyPanelEventModified(const QString &eventId);

    // 工具栏信号处理
    void onZoomInClicked();
    void onZoomOutClicked();
    void onFitToViewClicked();
    void onResetZoomClicked();
    void onAddTopEventClicked();
    void onAddIntermediateEventClicked();
    void onAddBasicEventClicked();
    void onAddUndevelopedEventClicked();
    void onDeleteSelectedClicked();

private:
    /**
     * @brief 创建UI界面
     */
    void createUi();
    
    /**
     * @brief 创建工具栏
     */
    void createToolBar();
    
    /**
     * @brief 连接信号和槽
     */
    void connectSignalsAndSlots();
    
    /**
     * @brief 添加新事件
     * @param type 事件类型
     * @param gateType 门类型
     * @param position 位置（可选，为空则使用默认位置）
     * @return 新创建的事件ID
     */
    QString addNewEvent(EventType type, GateType gateType = GateType::AND, const QPointF &position = QPointF());
    
    /**
     * @brief 删除事件
     * @param eventId 事件ID
     * @return 删除成功返回true
     */
    bool deleteEvent(const QString &eventId);
    
    /**
     * @brief 更新所有相关组件的显示
     * @param eventId 事件ID
     */
    void updateEventDisplay(const QString &eventId);
    
    /**
     * @brief 生成唯一的事件名称
     * @param baseName 基础名称
     * @return 唯一的事件名称
     */
    QString generateUniqueEventName(const QString &baseName) const;
    
    /**
     * @brief 生成唯一的事件ID
     * @return 唯一的事件ID
     */
    QString generateEventId() const;

    QSharedPointer<Project> m_project;  ///< 当前项目指针
    
    // UI组件
    QVBoxLayout *m_mainLayout;          ///< 主布局
    QToolBar *m_toolBar;                 ///< 工具栏
    QSplitter *m_horizontalSplitter;     ///< 水平分割器（左-中-右）
    QSplitter *m_verticalSplitter;       ///< 垂直分割器（中-下，但目前未使用）
    
    SymbolLibraryPanel *m_symbolLibraryPanel;  ///< 符号库面板
    PropertyPanel *m_propertyPanel;      ///< 属性面板
    FTAGraphicsScene *m_graphicsScene;   ///< 图形场景
    FTAGraphicsView *m_graphicsView;     ///< 图形视图
    
    // 工具栏动作
    QAction *m_zoomInAction;             ///< 放大
    QAction *m_zoomOutAction;            ///< 缩小
    QAction *m_fitToViewAction;          ///< 适应视图
    QAction *m_resetZoomAction;          ///< 重置缩放
    QAction *m_addTopEventAction;        ///< 添加顶部事件
    QAction *m_addIntermediateEventAction; ///< 添加中间事件
    QAction *m_addBasicEventAction;      ///< 添加基本事件
    QAction *m_addUndevelopedEventAction; ///< 添加未展开事件
    QAction *m_deleteSelectedAction;     ///< 删除选中
    
    // 用于跟踪是否正在处理选择变化（避免递归）
    bool m_isSelecting;
};

#endif // MAINWORKSPACE_H
