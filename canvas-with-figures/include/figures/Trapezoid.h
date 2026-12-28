#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "PolygonFigure.h"

class Trapezoid final : public PolygonFigure
{
public:
    Trapezoid() = default;
    Trapezoid(QGraphicsScene* scene,
              int x,
              int y,
              int base1,
              int base2,
              int height,
              const QPen& pen = FigureStyle::normalPen(),
              FigureType figureType = FigureType::Trapezoid);

    void SetSize(int w, int h) override;
    void SetSize(int base1, int base2, int height);

protected:
    [[nodiscard]] QPolygonF MakePolygon() const override;

private:
    int m_base1 = 0;
    int m_base2 = 0;
    int m_height = 0;
};

#endif // TRAPEZOID_H
