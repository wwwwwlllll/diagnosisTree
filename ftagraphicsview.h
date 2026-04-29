#ifndef FTAGRAPHICSVIEW_H
#define FTAGRAPHICSVIEW_H

#include <QGraphicsView>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QScrollBar>

#include "ftagraphicsscene.h"
#include <QSharedPointer>

/**
 * @brief FTA图形视图类
 * 
 * 该类实现了FTA树图形化编辑的视图组件，主要功能包括：
 * - 显示FTA图形场景
 * - 支持缩放操作（滚轮缩放）
 * - 支持平移操作（右键拖动或中键拖动）
 * - 支持键盘快捷键
 * - 提供合适的鼠标光标提示
 * 
 * 视图是Qt Graphics View框架的组件，负责将场景渲染到窗口。
 */
class FTAGraphicsView : public QGraphicsView
{
    Q_OBJECT

public:
    /**
     * @brief 构造函数
     * @param parent 父窗口指针
     */
    explicit FTAGraphicsView(QWidget *parent = nullptr);
    
    /**
     * @brief 析构函数
     */
    ~FTAGraphicsView();

    /**
     * @brief 设置场景
     * @param scene FTA图形场景指针
     */
    void setFTAScene(FTAGraphicsScene *scene);
    
    /**
     * @brief 获取场景
     * @return FTA图形场景指针
     */
    FTAGraphicsScene* ftaScene() const { return m_ftaScene; }

    /**
     * @brief 缩放到适应整个场景
     */
    void fitToView();
    
    /**
     * @brief 重置缩放比例
     */
    void resetZoom();
    
    /**
     * @brief 放大视图
     * @param factor 缩放因子（默认1.2）
     */
    void zoomIn(qreal factor = 1.2);
    
    /**
     * @brief 缩小视图
     * @param factor 缩放因子（默认0.8）
     */
    void zoomOut(qreal factor = 0.8);

signals:
    /**
     * @brief 缩放比例变化的信号
     * @param scaleFactor 新的缩放因子
     */
    void scaleChanged(qreal scaleFactor);

protected:
    /**
     * @brief 处理滚轮事件（用于缩放）
     * @param event 滚轮事件
     */
    void wheelEvent(QWheelEvent *event) override;
    
    /**
     * @brief 处理鼠标按下事件
     * @param event 鼠标事件
     */
    void mousePressEvent(QMouseEvent *event) override;
    
    /**
     * @brief 处理鼠标移动事件
     * @param event 鼠标事件
     */
    void mouseMoveEvent(QMouseEvent *event) override;
    
    /**
     * @brief 处理鼠标释放事件
     * @param event 鼠标事件
     */
    void mouseReleaseEvent(QMouseEvent *event) override;
    
    /**
     * @brief 处理按键事件
     * @param event 按键事件
     */
    void keyPressEvent(QKeyEvent *event) override;
    
    /**
     * @brief 处理绘制事件
     * @param event 绘制事件
     */
    void paintEvent(QPaintEvent *event) override;

private:
    /**
     * @brief 执行缩放
     * @param scaleFactor 缩放因子
     */
    void scaleView(qreal scaleFactor);

    FTAGraphicsScene *m_ftaScene;  ///< FTA图形场景指针
    
    // 平移状态
    bool m_isPanning;                ///< 是否正在平移
    QPoint m_lastPanPoint;           ///< 上一个平移点
    
    // 缩放配置
    qreal m_currentScale;            ///< 当前缩放因子
    qreal m_minScale;                ///< 最小缩放因子
    qreal m_maxScale;                ///< 最大缩放因子
    qreal m_zoomStep;                ///< 缩放步长
};

#endif // FTAGRAPHICSVIEW_H