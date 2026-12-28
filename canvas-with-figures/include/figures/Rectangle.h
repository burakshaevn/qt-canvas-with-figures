#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "Quadrilateral.h"

class Rectangle : public Quadrilateral
{
public:
    Rectangle() = default;
    Rectangle(QGraphicsScene* scene,
              int x,
              int y,
              int width,
              int height,
              const QPen& pen = FigureStyle::normalPen(),
              FigureType figureType = FigureType::Rectangle);
    ~Rectangle() override = default;
};

#endif // RECTANGLE_H
