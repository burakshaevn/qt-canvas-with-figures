#include "figures/Rhomb.h"

Rhomb::Rhomb(QGraphicsScene* scene,
             int x,
             int y,
             int side,
             int height,
             const QPen& pen,
             FigureType figureType)
    : PolygonFigure(scene, {x, y}, side, height, pen, figureType)
    , m_side(side)
    , m_height(height)
{
}

void Rhomb::SetSize(int side, int height)
{
    m_side = side;
    m_height = height;
    Figure::SetSize(side, height);
    SyncPolygon();
}

QPolygonF Rhomb::MakePolygon() const
{
    const int halfWidth = m_side / 2;
    const int halfHeight = m_height / 2;

    QPolygonF polygon;
    polygon << QPointF(halfWidth, 0)
            << QPointF(m_side, halfHeight)
            << QPointF(halfWidth, m_height)
            << QPointF(0, halfHeight);
    return polygon;
}
