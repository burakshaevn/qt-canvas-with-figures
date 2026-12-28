#ifndef RHOMB_H
#define RHOMB_H

#include "PolygonFigure.h"

class Rhomb final : public PolygonFigure
{
public:
    Rhomb() = default;
    Rhomb(QGraphicsScene* scene,
          int x,
          int y,
          int side,
          int height,
          const QPen& pen = FigureStyle::normalPen(),
          FigureType figureType = FigureType::Rhomb);

    void SetSize(int side, int height) override;

protected:
    [[nodiscard]] QPolygonF MakePolygon() const override;

private:
    int m_side = 0;
    int m_height = 0;
};

#endif // RHOMB_H
