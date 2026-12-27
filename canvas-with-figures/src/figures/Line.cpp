#include "figures/Line.h"

Line::Line(QGraphicsScene* scene, int x1, int y1, int x2, int y2, const QPen& pen)
    : Figure(scene, {x1, y1}, x2 - x1, y2 - y1, pen, FigureStyle::kPenWidth, FigureType::Line)
    , m_start(x1, y1)
    , m_end(x2, y2)
    , m_lineItem(new QGraphicsLineItem(0, 0, m_w, m_h))
{
    m_lineItem->setPen(m_pen);
    m_lineItem->setPos(x1, y1);
}

Line::~Line()
{
    RemoveFromScene();
}

void Line::SetCoords(int x, int y)
{
    const int dx = x - m_start.GetX();
    const int dy = y - m_start.GetY();

    m_start.SetX(x);
    m_start.SetY(y);
    m_end.MoveToX(dx);
    m_end.MoveToY(dy);
    Figure::SetCoords(x, y);
    SyncItem();
}

void Line::SetSize(int w, int h)
{
    Figure::SetSize(w, h);
    m_end.SetX(m_start.GetX() + w);
    m_end.SetY(m_start.GetY() + h);
    SyncItem();
}

void Line::UpdatePoints(int dx, int dy)
{
    m_start.MoveToX(dx);
    m_start.MoveToY(dy);
    m_end.MoveToX(dx);
    m_end.MoveToY(dy);
}

void Line::Show()
{
    if (!m_lineItem) {
        m_lineItem = new QGraphicsLineItem(0, 0, m_w, m_h);
    }
    if (m_scene && !m_lineItem->scene()) {
        m_scene->addItem(m_lineItem);
    }

    SyncItem();
    m_lineItem->setLine(0, 0, m_w, m_h);
    m_lineItem->setPen(m_pen);
    m_lineItem->setVisible(m_isVisible);
}

void Line::RemoveFromScene()
{
    DeleteItem(m_lineItem);
}

void Line::Rotate(int degrees)
{
    RotateItem(m_lineItem, degrees);
}

void Line::SetPen(const QPen& pen, int penWidth)
{
    Figure::SetPen(pen, penWidth);
    if (m_lineItem) {
        m_lineItem->setPen(m_pen);
    }
}

void Line::SetVisible(bool visible)
{
    Figure::SetVisible(visible);
    if (m_lineItem) {
        m_lineItem->setVisible(visible);
    }
}

int Line::GetX() const
{
    return m_start.GetX();
}

int Line::GetY() const
{
    return m_start.GetY();
}

void Line::SyncItem()
{
    if (m_lineItem) {
        m_lineItem->setLine(0, 0, m_w, m_h);
        m_lineItem->setPos(m_start.GetX(), m_start.GetY());
    }
}
