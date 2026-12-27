#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "Circle.h"

class Ellipse final : public Circle
{
public:
    Ellipse() = default;
    Ellipse(QGraphicsScene* scene,
            int x,
            int y,
            int radius1,
            int radius2,
            const QPen& pen = FigureStyle::normalPen());
};

#endif // ELLIPSE_H
