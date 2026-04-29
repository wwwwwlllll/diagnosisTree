#ifndef PROPERTYPANEL_H
#define PROPERTYPANEL_H

#include <QWidget>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>

#include "event.h"
#include "project.h"
#include <QSharedPointer>

/**
 * @brief 属性面板类
 * 
 * 该类实现了FTA项目中的属性编辑面板，主要功能包括：
 * - 显示选中事件的详细属性
 * - 允许编辑事件的名称、描述、类型等属性
 * - 显示和编辑门类型（对于中间事件和顶部事件）
 * - 显示和编辑概率值
 * - 显示事件的子事件列表
 * - 提供应用和取消修改的按钮
 */
class PropertyPanel : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    explicit PropertyPanel(QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~PropertyPanel();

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
     * @brief 显示指定事件的属性
     * @param eventId 事件ID
     */
    void showEventProperties(const QString &eventId);
    
    /**
     * @brief 清除当前显示的事件属性
     */
    void clearEventProperties();

signals:
    /**
     * @brief 事件属性已修改的信号
     * @param eventId 修改的事件ID
     */
    void eventModified(const QString &eventId);

private slots:
    void onApplyClicked();
    
    void onResetClicked();
    
    void onEventTypeChanged(int index);
    
    void onPropertyChanged();
    
    void onProbabilityInputModeChanged(int index);
    
    void onFailureRateOrTimeChanged();

private:
    /**
     * @brief 创建UI界面
     */
    void createUi();
    
    /**
     * @brief 创建无选择提示页面
     */
    void createNoSelectionPage();
    
    /**
     * @brief 创建事件属性编辑页面
     */
    void createEventPropertiesPage();
    
    /**
     * @brief 连接信号和槽
     */
    void connectSignalsAndSlots();
    
    /**
     * @brief 从事件加载属性到UI
     * @param event 事件对象的共享指针
     */
    void loadEventToUi(const QSharedPointer<Event> &event);
    
    /**
     * @brief 从UI保存属性到事件
     * @param event 事件对象的共享指针
     */
    void saveUiToEvent(const QSharedPointer<Event> &event);
    
    /**
     * @brief 更新UI控件的启用状态
     * 
     * 根据事件类型启用或禁用相关的属性控件
     */
    void updateUiEnabledState();
    
    /**
     * @brief 检查是否有未保存的修改
     * @return 如果有修改返回true
     */
    bool hasUnsavedChanges() const;
    
    /**
     * @brief 填充事件类型组合框
     */
    void populateEventTypeCombo();
    
    /**
     * @brief 填充门类型组合框
     */
    void populateGateTypeCombo();
    
    /**
     * @brief 更新按钮状态
     */
    void updateButtonStates();
    
    void updateProbabilityInputModeDisplay();
    void updateCalculatedProbability();

    QSharedPointer<Project> m_project;  ///< 当前项目指针
    QString m_currentEventId;            ///< 当前显示的事件ID
    bool m_isLoading;                     ///< 是否正在加载数据

    // UI组件
    QStackedWidget *m_stackedWidget;     ///< 堆叠窗口（用于切换不同页面）
    QWidget *m_noSelectionPage;          ///< 无选择提示页面
    QWidget *m_eventPropertiesPage;      ///< 事件属性编辑页面
    
    // 无选择页面组件
    QLabel *m_noSelectionLabel;          ///< 提示标签
    
    // 事件属性页面组件
    QGroupBox *m_basicInfoGroup;         ///< 基本信息分组
    QLineEdit *m_eventIdEdit;            ///< 事件ID输入框（只读）
    QLineEdit *m_eventNameEdit;          ///< 事件名称输入框
    QTextEdit *m_eventDescriptionEdit;   ///< 事件描述输入框
    QComboBox *m_eventTypeCombo;         ///< 事件类型组合框
    QComboBox *m_gateTypeCombo;          ///< 门类型组合框
    
    QGroupBox *m_probabilityGroup;       ///< 概率信息分组
    QComboBox *m_probabilityInputModeCombo; ///< 概率输入模式选择
    QDoubleSpinBox *m_probabilitySpin;   ///< 概率值输入框
    QLineEdit *m_probabilityUnitEdit;    ///< 概率单位输入框
    
    QWidget *m_failureRateWidget;        ///< 失效率+任务时间输入区域
    QDoubleSpinBox *m_failureRateSpin;   ///< 失效率输入框
    QComboBox *m_failureRateUnitCombo;   ///< 失效率单位选择
    QDoubleSpinBox *m_missionTimeSpin;   ///< 任务时间输入框
    QComboBox *m_missionTimeUnitCombo;   ///< 任务时间单位选择
    QLabel *m_calculatedProbabilityLabel; ///< 计算出的概率显示
    
    QGroupBox *m_relationsGroup;         ///< 关系信息分组
    QLabel *m_childEventsLabel;          ///< 子事件标签
    QLabel *m_childEventsList;           ///< 子事件列表显示
    
    // 按钮
    QPushButton *m_applyButton;          ///< 应用按钮
    QPushButton *m_resetButton;          ///< 重置按钮
};

#endif // PROPERTYPANEL_H