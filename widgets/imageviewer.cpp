#include "widgets/imageviewer.h"
#include "widgets/annotationrectitem.h"
#include <QWheelEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QScrollBar>
#include <cmath>

ImageViewer::ImageViewer(QWidget *parent) : QGraphicsView(parent)
{
    m_scene = new QGraphicsScene(this);
    setScene(m_scene);
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::NoDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);
    setViewportUpdateMode(QGraphicsView::SmartViewportUpdate);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setMinimumSize(640, 480);
    setStyleSheet("background-color: #2d2d2d; border: 2px solid #555;");
}

ImageViewer::Mode ImageViewer::mode() const { return m_mode; }

void ImageViewer::setMode(Mode mode)
{
    m_mode = mode;
    setDragMode(mode == Draw ? QGraphicsView::NoDrag : QGraphicsView::RubberBandDrag);
}

void ImageViewer::setImage(const QPixmap &pixmap)
{
    clearAnnotationItems();
    m_scene->clear();
    m_pixmapItem = nullptr; m_tempRect = nullptr;
    m_pixmapItem = m_scene->addPixmap(pixmap);
    m_scene->setSceneRect(pixmap.rect());
    m_zoomFactor = 1.0;
    zoomToFit();
}

void ImageViewer::zoomIn()  { applyZoom(1.25, viewport()->rect().center()); }
void ImageViewer::zoomOut() { applyZoom(0.8, viewport()->rect().center()); }

void ImageViewer::zoomToFit()
{
    if (!m_pixmapItem) return;
    fitInView(m_pixmapItem->boundingRect(), Qt::KeepAspectRatio);
    m_zoomFactor = transform().m11();
    emit mousePositionChanged(QPointF());
}

void ImageViewer::rotate90()
{
    if (!m_pixmapItem) return;
    m_rotation += 90.0;
    if (m_rotation >= 360.0) m_rotation -= 360.0;
    m_pixmapItem->setRotation(m_rotation);
}

double ImageViewer::currentZoom() const { return m_zoomFactor; }
double ImageViewer::currentRotation() const { return m_rotation; }

void ImageViewer::applyZoom(double factor, QPointF center)
{
    double nz = m_zoomFactor * factor;
    if (nz < 0.05 || nz > 20.0) return;
    m_zoomFactor = nz;
    scale(factor, factor);
}

void ImageViewer::startDrawing(int categoryId, const QColor &color)
{
    m_mode = Draw; m_drawCategoryId = categoryId; m_drawColor = color;
    m_isDrawing = false; setDragMode(QGraphicsView::NoDrag);
}

AnnotationRectItem* ImageViewer::addAnnotationItem(int boxIndex, int categoryId,
                                                     const QString &name, const QColor &color,
                                                     const QRectF &rect)
{
    auto *item = new AnnotationRectItem(rect, boxIndex, categoryId, name, color);
    m_scene->addItem(item);
    m_annotationItems.append(item);
    return item;
}

void ImageViewer::setAnnotationItems(const QList<AnnotationRectItem*> &items)
{
    clearAnnotationItems(); m_annotationItems = items;
}

void ImageViewer::clearAnnotationItems()
{
    for (auto *item : m_annotationItems) { m_scene->removeItem(item); delete item; }
    m_annotationItems.clear();
}

void ImageViewer::removeAnnotationItem(AnnotationRectItem *item)
{
    m_annotationItems.removeOne(item); m_scene->removeItem(item); delete item;
}

QList<AnnotationRectItem*> ImageViewer::annotationItems() const { return m_annotationItems; }

AnnotationRectItem* ImageViewer::selectedAnnotation() const
{
    auto sel = m_scene->selectedItems();
    for (auto *item : sel) {
        auto *ari = dynamic_cast<AnnotationRectItem*>(item);
        if (ari) return ari;
    }
    return nullptr;
}

QGraphicsPixmapItem* ImageViewer::pixmapItem() const { return m_pixmapItem; }

QPointF ImageViewer::sceneToImage(const QPointF &sp) const
{
    return m_pixmapItem ? m_pixmapItem->mapFromScene(sp) : sp;
}

void ImageViewer::wheelEvent(QWheelEvent *event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        applyZoom(event->angleDelta().y() > 0 ? 1.1 : 0.9, event->position().toPoint());
        return;
    }
    QGraphicsView::wheelEvent(event);
}

void ImageViewer::mousePressEvent(QMouseEvent *event)
{
    QPointF sp = mapToScene(event->pos());

    if (m_mode == Draw && event->button() == Qt::LeftButton) {
        m_isDrawing = true; m_drawStart = sp;
        QColor drawColor = m_drawColor.isValid() ? m_drawColor : QColor(0, 255, 128);
        QPen pen(drawColor, 3);
        pen.setCosmetic(true);
        pen.setStyle(Qt::SolidLine);
        QColor fillColor = drawColor;
        fillColor.setAlpha(40);
        m_tempRect = m_scene->addRect(QRectF(m_drawStart, m_drawStart), pen, fillColor);
        return;
    }

    if (m_mode == Edit && event->button() == Qt::LeftButton) {
        QGraphicsView::mousePressEvent(event); // 让场景处理选择
        auto *sel = selectedAnnotation();
        if (sel) emit boxSelected(sel->boxIndex());
        else emit boxDeselected();
        return;
    }
    QGraphicsView::mousePressEvent(event);
}

void ImageViewer::mouseMoveEvent(QMouseEvent *event)
{
    QPointF sp = mapToScene(event->pos());
    emit mousePositionChanged(sceneToImage(sp));

    if (m_isDrawing && m_tempRect) {
        m_tempRect->setRect(QRectF(m_drawStart, sp).normalized());
        return;
    }
    updateCursor(sp);
    QGraphicsView::mouseMoveEvent(event);
}

void ImageViewer::mouseReleaseEvent(QMouseEvent *event)
{
    QPointF sp = mapToScene(event->pos());

    if (m_isDrawing && m_tempRect) {
        m_isDrawing = false;
        QRectF r = QRectF(m_drawStart, sp).normalized();
        m_scene->removeItem(m_tempRect); delete m_tempRect; m_tempRect = nullptr;
        if (r.width() > 10 && r.height() > 10)
            emit boxCreated(m_drawStart, sp, m_drawCategoryId);
        return;
    }

    // 移动完成后通知
    if (m_mode == Edit) {
        auto *sel = selectedAnnotation();
        if (sel) emit boxModified(sel->boxIndex(), sel->rect());
    }
    QGraphicsView::mouseReleaseEvent(event);
}

void ImageViewer::keyPressEvent(QKeyEvent *event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        switch (event->key()) {
        case Qt::Key_Equal:  zoomIn(); return;
        case Qt::Key_Minus:  zoomOut(); return;
        case Qt::Key_0:      zoomToFit(); return;
        case Qt::Key_R:      rotate90(); return;
        }
    }
    QGraphicsView::keyPressEvent(event);
}

void ImageViewer::updateCursor(const QPointF &sp)
{
    if (m_mode != Edit) { setCursor(Qt::ArrowCursor); return; }
    for (auto *item : m_annotationItems) {
        switch (item->handleAt(item->mapFromScene(sp))) {
        case AnnotationRectItem::TopLeft:
        case AnnotationRectItem::BottomRight: setCursor(Qt::SizeFDiagCursor); return;
        case AnnotationRectItem::TopRight:
        case AnnotationRectItem::BottomLeft:  setCursor(Qt::SizeBDiagCursor); return;
        case AnnotationRectItem::Top:
        case AnnotationRectItem::Bottom:      setCursor(Qt::SizeVerCursor); return;
        case AnnotationRectItem::Left:
        case AnnotationRectItem::Right:       setCursor(Qt::SizeHorCursor); return;
        case AnnotationRectItem::Body:        setCursor(Qt::OpenHandCursor); return;
        default: break;
        }
    }
    setCursor(Qt::ArrowCursor);
}

void ImageViewer::drawBackground(QPainter *painter, const QRectF &rect)
{
    QGraphicsView::drawBackground(painter, rect);
}
