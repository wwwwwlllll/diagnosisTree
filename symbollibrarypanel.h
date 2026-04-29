#ifndef SYMBOLLIBRARYPANEL_H
#define SYMBOLLIBRARYPANEL_H

#include <QWidget>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QGridLayout>
#include <QSpacerItem>

#include "symbollibraryitem.h"
#include "project.h"
#include <QSharedPointer>

/**
 * @brief 符号库面板类
 * 
 * 该类实现了FTA树编辑的符号库面板，位于主界面左侧。
 * 提供图形化的符号展示，支持拖拽操作将符号添加到画布。
 * 
 * 主要功能：
 * - 分类显示FTA树所需的所有符号（事件类型和逻辑门）
 * - 支持鼠标拖拽符号到画布
 * - 显示符号的描述信息
 * - 与主工作区协调工作
 * 
 * 符号分类：
 * - 事件类型：顶事件、中间事件、基本事件、未展开事件
 * - 逻辑门：AND门、OR门、NOT门、XOR门、NAND门、NOR门、优先与门、禁门、顺序门
 */
class SymbolLibraryPanel : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    explicit SymbolLibraryPanel(QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~SymbolLibraryPanel();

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
     * @brief 刷新符号库显示
     */
    void refresh();

signals:
    /**
     * @brief 符号被拖拽的信号
     * @param symbolType 符号类型
     * @param isEvent 是否为事件符号
     */
    void symbolDragged(SymbolLibraryItem::SymbolType symbolType, bool isEvent);

private:
    /**
     * @brief 创建UI界面
     */
    void createUi();
    
    /**
     * @brief 创建事件类型符号组
     */
    void createEventSymbolsGroup();
    
    /**
     * @brief 创建逻辑门符号组
     */
    void createGateSymbolsGroup();
    
    /**
     * @brief 创建符号项
     * @param symbolType 符号类型
     * @param displayName 显示名称
     * @return 符号项指针
     */
    SymbolLibraryItem* createSymbolItem(SymbolLibraryItem::SymbolType symbolType, const QString &displayName);

    QSharedPointer<Project> m_project;  // 当前项目指针
    
    // UI组件
    QVBoxLayout *m_mainLayout;           // 主布局
    QScrollArea *m_scrollArea;           // 滚动区域
    QWidget *m_scrollWidget;             // 滚动内容部件
    QVBoxLayout *m_scrollLayout;         // 滚动内容布局
    
    // 事件类型符号组
    QGroupBox *m_eventsGroup;            // 事件类型分组
    QGridLayout *m_eventsLayout;         // 事件类型布局
    
    // 逻辑门符号组
    QGroupBox *m_gatesGroup;             // 逻辑门分组
    QGridLayout *m_gatesLayout;          // 逻辑门布局
    
    // 符号项列表
    QList<SymbolLibraryItem*> m_symbolItems;  // 所有符号项
};

#endif // SYMBOLLIBRARYPANEL_H
