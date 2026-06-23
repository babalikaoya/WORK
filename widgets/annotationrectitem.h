#ifndef ANNOTATIONRECTITEM_H
#define ANNOTATIONRECTITEM_H
#include <QGraphicsRectItem>
#include <QColor>

class AnnotationRectItem : public QGraphicsRectItem
{
public:
    enum HandleType { None = 0, TopLeft, TopRight, BottomLeft, BottomRight,
                      Top, Bottom, Left, Right, Body };
    AnnotationRectItem(const QRectF &rect, int boxIndex, int categoryId,
                       const QString &categoryName, const QColor &color,
                       QGraphicsItem *parent = nullptr);
    int boxIndex() const;
    int categoryId() const;
    QString categoryName() const;
    void setBoxIndex(int idx);
    void setCategory(int id, const QString &name, const QColor &color);
    HandleType handleAt(const QPointF &pos) const;
    QRectF handleRect(HandleType type) const;
    void setHighlighted(bool hl);
    bool isHighlighted() const;
    void updateAppearance();

protected:
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option,
               QWidget *widget) override;
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;

private:
    int m_boxIndex;
    int m_categoryId;
    QString m_categoryName;
    QColor m_color;
    bool m_highlighted = false;
    static constexpr double HANDLE_SIZE = 7.0;
    static constexpr double BORDER_THICK = 2.0;
};
#endif
