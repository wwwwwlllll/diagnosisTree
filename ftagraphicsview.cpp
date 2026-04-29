#include "ftagraphicsview.h"
#include <QApplication>
#include <QWheelEvent>
#include <QScrollBar>
#include <QtMath>

FTAGraphicsView::FTAGraphicsView(QWidget *parent)
    : QGraphicsView(parent)
    , m_ftaScene(nullptr)
    , m_isPanning(false)
    , m_currentScale(1.0)
    , m_minScale(0.1)
    , m_maxScale(5.0)
    , m_zoomStep(1.15)
{
    // 设置视图属性
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::TextAntialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    
    // 设置拖拽模式 - 使用橡皮筋选择
    setDragMode(QGraphicsView::RubberBandDrag);
    
    // 设置视口更新模式
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    
    // 设置交互标志
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);
    
    // 设置背景
    setBackgroundBrush(QBrush(QColor(250, 250, 250)));
    
    // 设置默认光标
    setCursor(Qt::ArrowCursor);
    
    // 启用拖放
    setAcceptDrops(true);
}

FTAGraphicsView::~FTAGraphicsView()
{
}

void FTAGraphicsView::setFTAScene(FTAGraphicsScene *scene)
{
    m_ftaScene = scene;
    setScene(scene);
    
    // 重置缩放
    resetZoom();
}

void FTAGraphicsView::fitToView()
{
    if (!scene()) {
        return;
    }
    
    // 获取场景边界
    QRectF sceneRect = scene()->itemsBoundingRect();
    
    // 如果场景为空，使用默认大小
    if (sceneRect.isEmpty()) {
        sceneRect = QRectF(-200, -200, 400, 400);
    }
    
    // 添加一些边距
    sceneRect.adjust(-50, -50, 50, 50);
    
    // 缩放到适应视图
    fitInView(sceneRect, Qt::KeepAspectRatio);
    
    // 更新当前缩放因子
    // 注意：fitInView 会自动应用变换，我们需要计算当前的缩放
    m_currentScale = transform().m11();
    
    emit scaleChanged(m_currentScale);
}

void FTAGraphicsView::resetZoom()
{
    // 重置变换矩阵
    resetTransform();
    m_currentScale = 1.0;
    
    emit scaleChanged(m_currentScale);
}

void FTAGraphicsView::zoomIn(qreal factor)
{
    scaleView(factor);
}

void FTAGraphicsView::zoomOut(qreal factor)
{
    scaleView(factor);
}

void FTAGraphicsView::wheelEvent(QWheelEvent *event)
{
    // 只有按住Ctrl键时才进行缩放
    if (event->modifiers() & Qt::ControlModifier) {
        // 获取滚轮 delta
        int delta = event->angleDelta().y();
        
        // 根据滚轮方向确定缩放因子
        qreal scaleFactor = (delta > 0) ? m_zoomStep : (1.0 / m_zoomStep);
        
        // 执行缩放
        scaleView(scaleFactor);
        
        // 接受事件
        event->accept();
    } else {
        // 不按住Ctrl键时，使用默认的滚轮行为（滚动）
        QGraphicsView::wheelEvent(event);
    }
}

void FTAGraphicsView::mousePressEvent(QMouseEvent *event)
{
    // 中键或右键开始平移
    if (event->button() == Qt::MiddleButton || 
        (event->button() == Qt::RightButton && !(event->modifiers() & Qt::ControlModifier))) {
        m_isPanning = true;
        m_lastPanPoint = event->pos();
        setCursor(Qt::ClosedHandCursor);
        event->accept();
        return;
    }
    
    // 左键点击空白区域时也可以开始平移（如果没有点击到任何项）
    if (event->button() == Qt::LeftButton) {
        QGraphicsItem *item = itemAt(event->pos());
        if (!item) {
            // 点击在空白区域，开始平移
            m_isPanning = true;
            m_lastPanPoint = event->pos();
            setCursor(Qt::ClosedHandCursor);
            event->accept();
            return;
        }
    }
    
    QGraphicsView::mousePressEvent(event);
}

void FTAGraphicsView::mouseMoveEvent(QMouseEvent *event)
{
    if (m_isPanning) {
        // 计算平移量
        QPoint delta = event->pos() - m_lastPanPoint;
        
        // 滚动条移动
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        
        // 更新上一个点
        m_lastPanPoint = event->pos();
        
        event->accept();
        return;
    }
    
    QGraphicsView::mouseMoveEvent(event);
}

void FTAGraphicsView::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_isPanning) {
        m_isPanning = false;
        setCursor(Qt::ArrowCursor);
        event->accept();
        return;
    }
    
    QGraphicsView::mouseReleaseEvent(event);
}

void FTAGraphicsView::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
        case Qt::Key_Plus:
        case Qt::Key_Equal:
            // 放大
            if (event->modifiers() & Qt::ControlModifier) {
                zoomIn(m_zoomStep);
                event->accept();
                return;
            }
            break;
            
        case Qt::Key_Minus:
            // 缩小
            if (event->modifiers() & Qt::ControlModifier) {
                zoomOut(1.0 / m_zoomStep);
                event->accept();
                return;
            }
            break;
            
        case Qt::Key_0:
            // 重置缩放
            if (event->modifiers() & Qt::ControlModifier) {
                resetZoom();
                event->accept();
                return;
            }
            break;
            
        case Qt::Key_F:
            // 适应视图
            fitToView();
            event->accept();
            return;
            
        case Qt::Key_Space:
            // 空格键 + 拖动 = 平移
            // 空格键按下时切换到平移模式
            // 这里简化处理，实际实现需要更复杂的逻辑
            break;
    }
    
    QGraphicsView::keyPressEvent(event);
}

void FTAGraphicsView::paintEvent(QPaintEvent *event)
{
    QGraphicsView::paintEvent(event);
}

void FTAGraphicsView::scaleView(qreal scaleFactor)
{
    // 计算新的缩放因子
    qreal newScale = m_currentScale * scaleFactor;
    
    // 检查缩放范围
    if (newScale < m_minScale || newScale > m_maxScale) {
        return;
    }
    
    // 应用缩放
    scale(scaleFactor, scaleFactor);
    
    // 更新当前缩放因子
    m_currentScale = newScale;
    
    // 发出缩放变化信号
    emit scaleChanged(m_currentScale);
}

void FTAGraphicsView::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-fta-symbol")) {
        event->acceptProposedAction();
    } else {
        QGraphicsView::dragEnterEvent(event);
    }
}

void FTAGraphicsView::dragMoveEvent(QDragMoveEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-fta-symbol")) {
        event->acceptProposedAction();
    } else {
        QGraphicsView::dragMoveEvent(event);
    }
}

void FTAGraphicsView::dragLeaveEvent(QDragLeaveEvent *event)
{
    QGraphicsView::dragLeaveEvent(event);
}

void FTAGraphicsView::dropEvent(QDropEvent *event)
{
    if (event->mimeData()->hasFormat("application/x-fta-symbol")) {
        // 将事件传递给场景
        QGraphicsView::dropEvent(event);
        event->acceptProposedAction();
    } else {
        QGraphicsView::dropEvent(event);
    }
}
