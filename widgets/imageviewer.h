#ifndef IMAGEVIEWER_H
#define IMAGEVIEWER_H
#include <QGraphicsView>
#include <QPointF>

class AnnotationRectItem;

class ImageViewer : public QGraphicsView
{
    Q_OBJECT
public:
    enum Mode { Browse, Draw, Edit };
    Q_ENUM(Mode)
    explicit ImageViewer(QWidget *parent = nullptr);
    void setMode(Mode mode);
    Mode mode() const;
    void setImage(const QPixmap &pixmap);
    void zoomIn();
    void zoomOut();
    void zoomToFit();
    void rotate90();
    double currentZoom() const;
    double currentRotation() const;
    void startDrawing(int categoryId, const QColor &color);
    AnnotationRectItem* addAnnotationItem(int boxIndex, int categoryId,
                                          const QString &name, const QColor &color,
                                          const QRectF &rect);
    void setAnnotationItems(const QList<AnnotationRectItem*> &items);
    QList<AnnotationRectItem*> annotationItems() const;
    void clearAnnotationItems();
    void removeAnnotationItem(AnnotationRectItem *item);
    AnnotationRectItem* selectedAnnotation() const;
    QGraphicsPixmapItem* pixmapItem() const;
    QPointF sceneToImage(const QPointF &scenePos) const;

signals:
    void mousePositionChanged(const QPointF &imagePos);
    void boxCreated(const QPointF &start, const QPointF &end, int categoryId);
    void boxModified(int boxIndex, const QRectF &newRect);
    void boxSelected(int boxIndex);
    void boxDeselected();

protected:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;

private:
    double m_zoomFactor = 1.0;
    double m_rotation = 0.0;
    Mode m_mode = Browse;
    QGraphicsScene *m_scene = nullptr;
    QGraphicsPixmapItem *m_pixmapItem = nullptr;
    QGraphicsRectItem *m_tempRect = nullptr;
    QList<AnnotationRectItem*> m_annotationItems;
    bool m_isDrawing = false;
    QPointF m_drawStart;
    int m_drawCategoryId = 0;
    QColor m_drawColor = Qt::red;
    void applyZoom(double factor, QPointF center);
    void updateCursor(const QPointF &scenePos);
};
#endif
