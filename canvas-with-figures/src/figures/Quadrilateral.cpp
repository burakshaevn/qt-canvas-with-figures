#include "figures/Quadrilateral.h"

Quadrilateral::Quadrilateral(QGraphicsScene* scene,
                             int x,
                             int y,
                             int width,
                             int height,
                             const QPen& pen,
                             FigureType figureType)
    : Figure(scene, {x, y}, width, height, pen, FigureStyle::kPenWidth, figureType)
    , m_rectItem(new QGraphicsRectItem(0, 0, width, height))
{
    m_rectItem->setPen(m_pen);
    m_rectItem->setPos(x, y);
}

Quadrilateral::~Quadrilateral()
{
    RemoveFromScene();
}

void Quadrilateral::Show()
{
    if (!m_rectItem) {
        m_rectItem = new QGraphicsRectItem(0, 0, m_w, m_h);
    }
    if (m_scene && !m_rectItem->scene()) {
        m_scene->addItem(m_rectItem);
    }

    SyncItem();
    m_rectItem->setPos(m_position.GetX(), m_position.GetY());
    m_rectItem->setPen(m_pen);
    m_rectItem->setVisible(m_isVisible);
}

void Quadrilateral::RemoveFromScene()
{
    DeleteItem(m_rectItem);
}

void Quadrilateral::Rotate(int degrees)
{
    RotateItem(m_rectItem, degrees);
}

void Quadrilateral::SetCoords(int x, int y)
{
    Figure::SetCoords(x, y);
    if (m_rectItem) {
        m_rectItem->setPos(x, y);
    }
}

void Quadrilateral::SetSize(int w, int h)
{
    Figure::SetSize(w, h);
    SyncItem();
}

void Quadrilateral::SetPen(const QPen& pen, int penWidth)
{
    Figure::SetPen(pen, penWidth);
    if (m_rectItem) {
        m_rectItem->setPen(m_pen);
    }
}

void Quadrilateral::SetVisible(bool visible)
{
    Figure::SetVisible(visible);
    if (m_rectItem) {
        m_rectItem->setVisible(visible);
    }
}

void Quadrilateral::SyncItem()
{
    if (m_rectItem) {
        m_rectItem->setRect(0, 0, m_w, m_h);
    }
}
