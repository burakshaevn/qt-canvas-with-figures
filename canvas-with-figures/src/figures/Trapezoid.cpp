#include "figures/Trapezoid.h"

Trapezoid::Trapezoid(QGraphicsScene* scene,
                     int x,
                     int y,
                     int base1,
                     int base2,
                     int height,
                     const QPen& pen,
                     FigureType figureType)
    : PolygonFigure(scene, {x, y}, base1, height, pen, figureType)
    , m_base1(base1)
    , m_base2(base2)
    , m_height(height)
{
}

void Trapezoid::SetSize(int w, int h)
{
    SetSize(w, w / 2, h);
}

void Trapezoid::SetSize(int base1, int base2, int height)
{
    m_base1 = base1;
    m_base2 = base2;
    m_height = height;
    Figure::SetSize(base1, height);
    SyncPolygon();
}

QPolygonF Trapezoid::MakePolygon() const
{
    const int offset = (m_base1 - m_base2) / 2;

    QPolygonF polygon;
    polygon << QPointF(0, 0)
            << QPointF(m_base1, 0)
            << QPointF(m_base1 - offset, m_height)
            << QPointF(offset, m_height);
    return polygon;
}
