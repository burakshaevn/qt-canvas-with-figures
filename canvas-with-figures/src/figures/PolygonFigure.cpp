#include "figures/PolygonFigure.h"

PolygonFigure::PolygonFigure(QGraphicsScene* scene,
                             Point position,
                             int w,
                             int h,
                             const QPen& pen,
                             FigureType figureType)
    : Figure(scene, position, w, h, pen, FigureStyle::kPenWidth, figureType)
{
}

PolygonFigure::~PolygonFigure()
{
    RemoveFromScene();
}

void PolygonFigure::Show()
{
    if (!m_polygonItem) {
        m_polygonItem = new QGraphicsPolygonItem;
    }
    if (m_scene && !m_polygonItem->scene()) {
        m_scene->addItem(m_polygonItem);
    }

    SyncPolygon();
    m_polygonItem->setPos(m_position.GetX(), m_position.GetY());
    m_polygonItem->setPen(m_pen);
    m_polygonItem->setVisible(m_isVisible);
}

void PolygonFigure::RemoveFromScene()
{
    DeleteItem(m_polygonItem);
}

void PolygonFigure::Rotate(int degrees)
{
    RotateItem(m_polygonItem, degrees);
}

void PolygonFigure::SetPen(const QPen& pen, int penWidth)
{
    Figure::SetPen(pen, penWidth);
    if (m_polygonItem) {
        m_polygonItem->setPen(m_pen);
    }
}

void PolygonFigure::SetVisible(bool visible)
{
    Figure::SetVisible(visible);
    if (m_polygonItem) {
        m_polygonItem->setVisible(visible);
    }
}

void PolygonFigure::SyncPolygon()
{
    if (m_polygonItem) {
        m_polygonItem->setPolygon(MakePolygon());
    }
}
