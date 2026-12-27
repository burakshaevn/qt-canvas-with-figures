#include "figures/Ellipse.h"

Ellipse::Ellipse(QGraphicsScene* scene,
                 int x,
                 int y,
                 int radius1,
                 int radius2,
                 const QPen& pen)
    : Circle(scene, x, y, radius1, radius2, pen, FigureType::Ellipse)
{
}
