#include "figures/Ring.h"

#include <algorithm>

Ring::Ring(QGraphicsScene* scene,
           int x,
           int y,
           int outerRadius,
           int innerRadius,
           const QPen& pen)
    : Figure(scene, {x, y}, outerRadius * 2, outerRadius * 2, pen, FigureStyle::kPenWidth, FigureType::Ring)
    , m_outerCircle(scene, x, y, outerRadius, outerRadius, pen, FigureType::Circle)
    , m_innerCircle(scene, x, y, innerRadius, innerRadius, pen, FigureType::Circle)
{
    UpdateInnerPosition();
}

void Ring::SetCoords(int x, int y)
{
    Figure::SetCoords(x, y);
    m_outerCircle.SetCoords(x, y);
    UpdateInnerPosition();
}

void Ring::SetSize(int w, int h)
{
    const int diameter = std::max(0, std::min(w, h));
    const int innerDiameter = diameter / 2;

    Figure::SetSize(diameter, diameter);
    m_outerCircle.SetSize(diameter, diameter);
    m_innerCircle.SetSize(innerDiameter, innerDiameter);
    UpdateInnerPosition();
}

void Ring::UpdatePoints(int dx, int dy)
{
    m_outerCircle.MoveTo(dx, dy);
    m_innerCircle.MoveTo(dx, dy);
    UpdateInnerPosition();
}

void Ring::Show()
{
    UpdateInnerPosition();
    m_outerCircle.Show();
    m_innerCircle.Show();
}

void Ring::RemoveFromScene()
{
    m_outerCircle.RemoveFromScene();
    m_innerCircle.RemoveFromScene();
}

void Ring::SetPen(const QPen& pen, int penWidth)
{
    Figure::SetPen(pen, penWidth);
    m_outerCircle.SetPen(pen, penWidth);
    m_innerCircle.SetPen(pen, penWidth);
}

void Ring::SetVisible(bool visible)
{
    Figure::SetVisible(visible);
    m_outerCircle.SetVisible(visible);
    m_innerCircle.SetVisible(visible);
}

int Ring::GetX() const
{
    return m_outerCircle.GetX();
}

int Ring::GetY() const
{
    return m_outerCircle.GetY();
}

int Ring::GetW() const
{
    return m_outerCircle.GetW();
}

int Ring::GetH() const
{
    return m_outerCircle.GetH();
}

bool Ring::GetVisible() const
{
    return m_isVisible;
}

void Ring::UpdateInnerPosition()
{
    const int innerX = m_outerCircle.GetX()
                       + (m_outerCircle.GetW() - m_innerCircle.GetW()) / 2;
    const int innerY = m_outerCircle.GetY()
                       + (m_outerCircle.GetH() - m_innerCircle.GetH()) / 2;
    m_innerCircle.SetCoords(innerX, innerY);
}
