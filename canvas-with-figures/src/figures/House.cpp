#include "figures/House.h"

#include <algorithm>

House::House(QGraphicsScene* scene, int x, int y, int size, const QPen& pen)
    : Figure(scene, {x, y}, size, size + size / 2, pen, FigureStyle::kPenWidth, FigureType::House)
    , m_base(scene, x, y + size / 2, size, pen)
    , m_roofLeft(scene, x, y + size / 2, x + size / 2, y, pen)
    , m_roofRight(scene, x + size, y + size / 2, x + size / 2, y, pen)
    , m_roofBottom(scene, x, y + size / 2, x + size, y + size / 2, pen)
    , m_roofHeight(size / 2)
{
}

void House::SetCoords(int x, int y)
{
    Figure::SetCoords(x, y);
    UpdateGeometry();
}

void House::SetSize(int w, int h)
{
    const int size = std::max(1, std::min(w, (h * 2) / 3));
    m_roofHeight = size / 2;
    Figure::SetSize(size, size + m_roofHeight);
    UpdateGeometry();
}

void House::UpdatePoints(int dx, int dy)
{
    Q_UNUSED(dx)
    Q_UNUSED(dy)
    UpdateGeometry();
}

void House::Show()
{
    UpdateGeometry();
    m_base.Show();
    m_roofLeft.Show();
    m_roofRight.Show();
    m_roofBottom.Show();
}

void House::RemoveFromScene()
{
    m_base.RemoveFromScene();
    m_roofLeft.RemoveFromScene();
    m_roofRight.RemoveFromScene();
    m_roofBottom.RemoveFromScene();
}

void House::SetPen(const QPen& pen, int penWidth)
{
    Figure::SetPen(pen, penWidth);
    m_base.SetPen(pen, penWidth);
    m_roofLeft.SetPen(pen, penWidth);
    m_roofRight.SetPen(pen, penWidth);
    m_roofBottom.SetPen(pen, penWidth);
}

void House::SetVisible(bool visible)
{
    Figure::SetVisible(visible);
    m_base.SetVisible(visible);
    m_roofLeft.SetVisible(visible);
    m_roofRight.SetVisible(visible);
    m_roofBottom.SetVisible(visible);
}

int House::GetX() const
{
    return m_position.GetX();
}

int House::GetY() const
{
    return m_position.GetY();
}

int House::GetW() const
{
    return m_w;
}

int House::GetH() const
{
    return m_h;
}

bool House::GetVisible() const
{
    return m_isVisible;
}

void House::UpdateGeometry()
{
    const int x = m_position.GetX();
    const int y = m_position.GetY();
    const int size = m_w;

    m_base.SetCoords(x, y + m_roofHeight);
    m_base.SetSize(size, size);

    m_roofLeft.SetCoords(x, y + m_roofHeight);
    m_roofLeft.SetSize(size / 2, -m_roofHeight);

    m_roofRight.SetCoords(x + size, y + m_roofHeight);
    m_roofRight.SetSize(-(size - size / 2), -m_roofHeight);

    m_roofBottom.SetCoords(x, y + m_roofHeight);
    m_roofBottom.SetSize(size, 0);
}
