#ifndef SYMBOLLIBRARYITEM_H
#define SYMBOLLIBRARYITEM_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QMouseEvent>
#include <QDrag>
#include <QMimeData>
#include <QPainter>

#include "event.h"

/**
 * @brief 符号库项类
 * 
 * 该类表示符号库中的单个符号项，用于展示FTA树编辑所需的各种符号。
 * 支持拖拽操作，可以将符号从符号库拖拽到画布上。
 * 
 * 主要功能：
 * - 图形化显示FTA符号（事件类型和逻辑门）
 * - 支持鼠标拖拽操作
 * - 存储符号的类型信息
 */
class SymbolLibraryItem : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief 符号类型枚举
     * 
     * 定义符号库中可使用的符号类型
     */
    enum class SymbolType {
        // 事件类型
        TopEvent,           // 顶事件
        IntermediateEvent,  // 中间事件
        BasicEvent,         // 基本事件
        UndevelopedEvent,   // 未展开事件
        
        // 逻辑门类型
        GateAND,            // 与门
        GateOR,             // 或门
        GateNOT,            // 非门
        GateXOR,            // 异或门
        GateNAND,           // 与非门
        GateNOR,            // 或非门
        GatePriorityAND,    // 优先与门
        GateInhibit,        // 禁门
        GateSequence        // 顺序门
    };

    /**
     * @brief 构造函数
     * @param symbolType 符号类型
     * @param displayName 显示名称
     * @param parent 父窗口指针
     */
    explicit SymbolLibraryItem(SymbolType symbolType, const QString &displayName, QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~SymbolLibraryItem();

    /**
     * @brief 获取符号类型
     * @return 符号类型
     */
    SymbolType symbolType() const { return m_symbolType; }
    
    /**
     * @brief 获取显示名称
     * @return 显示名称
     */
    QString displayName() const { return m_displayName; }
    
    /**
     * @brief 获取事件类型（仅对事件符号有效）
     * @return 事件类型
     */
    EventType eventType() const;
    
    /**
     * @brief 获取门类型（仅对逻辑门符号有效）
     * @return 门类型
     */
    GateType gateType() const;
    
    /**
     * @brief 判断是否为事件符号
     * @return 如果是事件符号返回true
     */
    bool isEventSymbol() const;
    
    /**
     * @brief 判断是否为逻辑门符号
     * @return 如果是逻辑门符号返回true
     */
    bool isGateSymbol() const;

protected:
    /**
     * @brief 重写绘制事件
     * @param event 绘制事件
     */
    void paintEvent(QPaintEvent *event) override;
    
    /**
     * @brief 重写鼠标按下事件
     * @param event 鼠标事件
     */
    void mousePressEvent(QMouseEvent *event) override;
    
    /**
     * @brief 重写鼠标移动事件
     * @param event 鼠标事件
     */
    void mouseMoveEvent(QMouseEvent *event) override;
    
    /**
     * @brief 重写进入事件
     * @param event 进入事件
     */
    void enterEvent(QEnterEvent *event) override;
    
    /**
     * @brief 重写离开事件
     * @param event 离开事件
     */
    void leaveEvent(QEvent *event) override;

private:
    /**
     * @brief 绘制符号图标
     * @param painter 画家对象
     * @param rect 绘制区域
     */
    void drawSymbolIcon(QPainter *painter, const QRect &rect);
    
    /**
     * @brief 根据符号类型获取描述文本
     * @return 描述文本
     */
    QString getSymbolDescription() const;

    SymbolType m_symbolType;    // 符号类型
    QString m_displayName;       // 显示名称
    QPoint m_dragStartPosition;  // 拖拽起始位置
    bool m_isHovered;            // 是否悬停
};

#endif // SYMBOLLIBRARYITEM_H
