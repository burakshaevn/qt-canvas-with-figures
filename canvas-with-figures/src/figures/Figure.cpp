#include "figures/Figure.h"

#include <QRectF>

Figure::Figure() = default;

Figure::Figure(QGraphicsScene* scene,
               Point position,
               int w,
               int h,
               const QPen& pen,
               int penWidth,
               FigureType figureType)
    : m_scene(scene)
    , m_position(position)
    , m_w(w)
    , m_h(h)
    , m_pen(pen)
    , m_figureType(figureType)
{
    m_pen.setWidth(penWidth);
}

Figure::~Figure() = default;

void Figure::MoveTo(int dx, int dy)
{
    m_position.MoveToX(dx);
    m_position.MoveToY(dy);
    UpdatePoints(dx, dy);
    Show();
}

void Figure::UpdatePoints(int dx, int dy)
{
    Q_UNUSED(dx)
    Q_UNUSED(dy)
}

void Figure::Rotate(int degrees)
{
    Q_UNUSED(degrees)
}

void Figure::SetCoords(int x, int y)
{
    m_position.SetX(x);
    m_position.SetY(y);
}

int Figure::GetX() const
{
    return m_position.GetX();
}

int Figure::GetY() const
{
    return m_position.GetY();
}

void Figure::SetSize(int w, int h)
{
    m_w = w;
    m_h = h;
}

int Figure::GetW() const
{
    return m_w;
}

int Figure::GetH() const
{
    return m_h;
}

void Figure::SetPen(const QPen& pen, int penWidth)
{
    m_pen = pen;
    m_pen.setWidth(penWidth);
}

QPen Figure::GetPen() const
{
    return m_pen;
}

void Figure::SetVisible(bool visible)
{
    m_isVisible = visible;
}

bool Figure::GetVisible() const
{
    return m_isVisible;
}

void Figure::SetFigureType(FigureType figureType)
{
    m_figureType = figureType;
}

FigureType Figure::GetFigureType() const
{
    return m_figureType;
}

void Figure::RotateItem(QGraphicsItem* item, int degrees)
{
    if (!item || !item->scene()) {
        return;
    }

    const qreal previousRotation = item->rotation();
    item->setRotation(previousRotation + degrees);

    const QRectF itemBounds = item->mapToScene(item->boundingRect()).boundingRect();
    if (!item->scene()->sceneRect().contains(itemBounds)) {
        item->setRotation(previousRotation);
    }
}
