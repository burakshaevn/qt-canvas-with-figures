#include "figures/Ring.h"

Ring::Ring() = default;

Ring::Ring(QGraphicsScene* scene, int x, int y, int outer_radius_1, int inner_radius_1, const QPen& pen)
    : outer_Circle(scene, x, y, outer_radius_1, outer_radius_1, pen)
    , inner_Circle(scene, x, y, inner_radius_1, inner_radius_1, pen)
{
    SetFigureType(FigureType::Ring);
    qDebug() << "Создано кольцо с центром в (" << x << ',' << y << "), внешним радиусом "
             << outer_radius_1 << " и внутренним радиусом " << inner_radius_1 << '.';
}

Ring::~Ring() = default;

void Ring::UpdatePoints(const int dx, const int dy) {
    outer_Circle.MoveTo(dx, dy);
    int innerX = outer_Circle.GetX() + (outer_Circle.GetW() - inner_Circle.GetW()) / 2;
    int innerY = outer_Circle.GetY() + (outer_Circle.GetH() - inner_Circle.GetH()) / 2;
    inner_Circle.SetCoords(innerX, innerY);
}

void Ring::SetCoords(const int x, const int y) {
    outer_Circle.SetSize(x, y);
    int innerX = outer_Circle.GetX() + outer_Circle.GetW() / 2 - inner_Circle.GetW() / 2;
    int innerY = outer_Circle.GetY() + outer_Circle.GetH() / 2 - inner_Circle.GetH() / 2;
    inner_Circle.SetCoords(innerX, innerY);
}
int Ring::GetX() const {
    return outer_Circle.GetX();
}
int Ring::GetY() const {
    return outer_Circle.GetY();
}

void Ring::SetSize(int outer_radius, int inner_radius) {
    m_w = outer_radius;
    m_h = outer_radius;
    inner_radius /= 2;
    outer_Circle.SetSize(outer_radius, outer_radius);
    inner_Circle.SetSize(inner_radius, inner_radius);
}
int Ring::GetW() const {
    return outer_Circle.GetW();
}
int Ring::GetH() const {
    return outer_Circle.GetH();
}

void Ring::Show() {
    outer_Circle.Show();

    int innerX = outer_Circle.GetX() + outer_Circle.GetW() / 2 - inner_Circle.GetW() / 2;
    int innerY = outer_Circle.GetY() + outer_Circle.GetH() / 2 - inner_Circle.GetH() / 2;
    inner_Circle.SetCoords(innerX, innerY);

    inner_Circle.Show();
}

void Ring::SetPen(const QPen& pen, const int m_penwidth) {
    outer_Circle.SetPen(pen, m_penwidth);
    inner_Circle.SetPen(pen, m_penwidth);
}

void Ring::SetVisible(bool visible) {
    outer_Circle.SetVisible(visible);
    inner_Circle.SetVisible(visible);
}
bool Ring::GetVisible() const {
    return outer_Circle.GetVisible();
}

void Ring::RemoveFromScene() {
    outer_Circle.RemoveFromScene();
    inner_Circle.RemoveFromScene();
}
