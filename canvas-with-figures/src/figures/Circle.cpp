#include "figures/Circle.h"

Circle::Circle(QGraphicsScene* scene,
               int x,
               int y,
               int radius1,
               int radius2,
               const QPen& pen,
               FigureType figureType)
    : Figure(scene, {x, y}, radius1 * 2, radius2 * 2, pen, FigureStyle::kPenWidth, figureType)
    , m_circleItem(new QGraphicsEllipseItem(0, 0, radius1 * 2, radius2 * 2))
{
    m_circleItem->setPen(m_pen);
    m_circleItem->setPos(x, y);
}

Circle::~Circle()
{
    RemoveFromScene();
}

void Circle::SetSize(int w, int h)
{
    if (m_figureType == FigureType::Circle) {
        h = w;
    }
    Figure::SetSize(w, h);
    SyncItem();
}

void Circle::Show()
{
    if (!m_circleItem) {
        m_circleItem = new QGraphicsEllipseItem(0, 0, m_w, m_h);
    }
    if (m_scene && !m_circleItem->scene()) {
        m_scene->addItem(m_circleItem);
    }

    SyncItem();
    m_circleItem->setPos(m_position.GetX(), m_position.GetY());
    m_circleItem->setPen(m_pen);
    m_circleItem->setVisible(m_isVisible);
}

void Circle::RemoveFromScene()
{
    DeleteItem(m_circleItem);
}

void Circle::Rotate(int degrees)
{
    RotateItem(m_circleItem, degrees);
}

void Circle::SetPen(const QPen& pen, int penWidth)
{
    Figure::SetPen(pen, penWidth);
    if (m_circleItem) {
        m_circleItem->setPen(m_pen);
    }
}

void Circle::SetVisible(bool visible)
{
    Figure::SetVisible(visible);
    if (m_circleItem) {
        m_circleItem->setVisible(visible);
    }
}

void Circle::SyncItem()
{
    if (m_circleItem) {
        m_circleItem->setRect(0, 0, m_w, m_h);
    }
}
