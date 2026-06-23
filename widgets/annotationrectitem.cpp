#include "widgets/annotationrectitem.h"
#include <QPainter>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QFontMetrics>

AnnotationRectItem::AnnotationRectItem(const QRectF &rect, int boxIndex,
                                         int categoryId, const QString &categoryName,
                                         const QColor &color, QGraphicsItem *parent)
    : QGraphicsRectItem(rect, parent)
    , m_boxIndex(boxIndex), m_categoryId(categoryId)
    , m_categoryName(categoryName), m_color(color)
{
    setFlags(QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemIsMovable
             | QGraphicsItem::ItemSendsGeometryChanges);
    setAcceptHoverEvents(true);
    updateAppearance();
}

int AnnotationRectItem::boxIndex() const { return m_boxIndex; }
int AnnotationRectItem::categoryId() const { return m_categoryId; }
QString AnnotationRectItem::categoryName() const { return m_categoryName; }

void AnnotationRectItem::setBoxIndex(int idx) { m_boxIndex = idx; }

void AnnotationRectItem::setCategory(int id, const QString &name, const QColor &color)
{
    m_categoryId = id; m_categoryName = name; m_color = color;
    updateAppearance(); update();
}

void AnnotationRectItem::setHighlighted(bool hl) { m_highlighted = hl; updateAppearance(); update(); }
bool AnnotationRectItem::isHighlighted() const { return m_highlighted; }

void AnnotationRectItem::updateAppearance()
{
    QColor border = m_highlighted ? QColor(255, 255, 0) : m_color;
    QPen pen(border, BORDER_THICK);
    pen.setCosmetic(true);
    setPen(pen);
}

AnnotationRectItem::HandleType AnnotationRectItem::handleAt(const QPointF &pos) const
{
    const double hs = HANDLE_SIZE;
    QRectF r = rect();
    if (QRectF(r.left()-hs, r.top()-hs, hs*2, hs*2).contains(pos))     return TopLeft;
    if (QRectF(r.right()-hs, r.top()-hs, hs*2, hs*2).contains(pos))    return TopRight;
    if (QRectF(r.left()-hs, r.bottom()-hs, hs*2, hs*2).contains(pos))  return BottomLeft;
    if (QRectF(r.right()-hs, r.bottom()-hs, hs*2, hs*2).contains(pos)) return BottomRight;
    if (QRectF(r.left()+hs, r.top()-hs, r.width()-hs*2, hs*2).contains(pos))   return Top;
    if (QRectF(r.left()+hs, r.bottom()-hs, r.width()-hs*2, hs*2).contains(pos)) return Bottom;
    if (QRectF(r.left()-hs, r.top()+hs, hs*2, r.height()-hs*2).contains(pos))  return Left;
    if (QRectF(r.right()-hs, r.top()+hs, hs*2, r.height()-hs*2).contains(pos)) return Right;
    if (r.contains(pos)) return Body;
    return None;
}

QRectF AnnotationRectItem::handleRect(HandleType type) const
{
    const double hs = HANDLE_SIZE;
    QRectF r = rect();
    switch (type) {
    case TopLeft:     return QRectF(r.left()-hs, r.top()-hs, hs*2, hs*2);
    case TopRight:    return QRectF(r.right()-hs, r.top()-hs, hs*2, hs*2);
    case BottomLeft:  return QRectF(r.left()-hs, r.bottom()-hs, hs*2, hs*2);
    case BottomRight: return QRectF(r.right()-hs, r.bottom()-hs, hs*2, hs*2);
    case Top:     return QRectF(r.left()+hs, r.top()-hs, r.width()-hs*2, hs*2);
    case Bottom:  return QRectF(r.left()+hs, r.bottom()-hs, r.width()-hs*2, hs*2);
    case Left:    return QRectF(r.left()-hs, r.top()+hs, hs*2, r.height()-hs*2);
    case Right:   return QRectF(r.right()-hs, r.top()+hs, hs*2, r.height()-hs*2);
    default:      return QRectF();
    }
}

void AnnotationRectItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option); Q_UNUSED(widget);
    QColor drawColor = m_highlighted ? QColor(255, 255, 0) : m_color;
    QPen borderPen(drawColor, BORDER_THICK);
    borderPen.setCosmetic(true);
    painter->setPen(borderPen);
    QColor fill = drawColor; fill.setAlpha(30);
    painter->setBrush(fill);
    painter->drawRect(rect());

    if (isSelected() || m_highlighted) {
        painter->setPen(QPen(Qt::white, 1));
        painter->setBrush(QColor(255, 255, 0, 180));
        for (int t = TopLeft; t <= Right; ++t)
            painter->drawRect(handleRect(static_cast<HandleType>(t)));
    }

    // 使用系统默认字体（Windows 上通常支持中英文，无需硬编码字体名）
    QFont font = QFont(QString(), 10, QFont::Bold);
    font.setStyleHint(QFont::SansSerif);
    painter->setFont(font);
    QString label = m_categoryName;
    QFontMetrics fm(font);
    int tw = fm.horizontalAdvance(label) + 8;
    int th = fm.height() + 2;
    QRectF lbg(rect().x(), rect().y() - th, tw, th);
    painter->setPen(Qt::NoPen);
    painter->setBrush(drawColor);
    painter->drawRect(lbg);
    painter->setPen(Qt::white);
    painter->drawText(lbg, Qt::AlignCenter, label);
}

QVariant AnnotationRectItem::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemSelectedChange && scene())
        setHighlighted(value.toBool());
    return QGraphicsRectItem::itemChange(change, value);
}
