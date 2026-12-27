#include "figures/Circle.h"

Circle::Circle() = default;

Circle::Circle(QGraphicsScene *scene,
               int x,
               int y,
               int radius_1,
               int radius_2,
               const QPen &pen,
               const FigureType &figure_type)
    : Figure(scene, {x, y}, radius_1 * 2, radius_2 * 2, pen, 3, figure_type)
    , m_radius1(radius_1)
    , m_radius2(radius_2)
{
    m_circleItem = new QGraphicsEllipseItem(0, 0, m_radius1 * 2, m_radius2 * 2);
    m_circleItem->setPen(pen);
    SetFigureType(FigureType::Circle);
    qDebug() << "Создана окружность с центром в (" << x << ',' << y << ") и радиусом " << radius_1 << " и внутренним радиусом " << radius_2 << '.';
}

Circle::~Circle() = default;

void Circle::SetSize(const int w, const int h) {
    m_radius1 = m_radius2 = w / 2;
    if (m_circleItem) {
        m_circleItem->setRect(0, 0, m_radius1 * 2, m_radius1 * 2);
    }
}

void Circle::Show() {
    if (!m_circleItem) {
        m_circleItem = new QGraphicsEllipseItem(0, 0, m_radius1 * 2, m_radius2 * 2);
    }

    if (m_circleItem && !m_circleItem->scene()) {
        m_scene->addItem(m_circleItem);
    }
    m_circleItem->setPos(m_position.GetX(), m_position.GetY());
    m_circleItem->setPen(m_pen);
    m_circleItem->setVisible(m_isVisible);
}

void Circle::RemoveFromScene() {
    if (m_circleItem && m_circleItem->scene() == m_scene) {
        m_scene->removeItem(m_circleItem);
        delete m_circleItem;
        m_circleItem = nullptr;
    }
}
