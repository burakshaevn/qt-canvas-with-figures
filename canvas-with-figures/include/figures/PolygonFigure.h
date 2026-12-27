#ifndef POLYGON_FIGURE_H
#define POLYGON_FIGURE_H

#include "Figure.h"

#include <QGraphicsPolygonItem>
#include <QPolygonF>

class PolygonFigure : public Figure
{
public:
    ~PolygonFigure() override;

    void Show() override;
    void RemoveFromScene() override;
    void Rotate(int degrees) override;
    void SetPen(const QPen& pen, int penWidth) override;
    void SetVisible(bool visible) override;

protected:
    PolygonFigure() = default;
    PolygonFigure(QGraphicsScene* scene,
                  Point position,
                  int w,
                  int h,
                  const QPen& pen,
                  FigureType figureType);

    [[nodiscard]] virtual QPolygonF MakePolygon() const = 0;
    void SyncPolygon();

    QGraphicsPolygonItem* m_polygonItem = nullptr;
};

#endif // POLYGON_FIGURE_H
