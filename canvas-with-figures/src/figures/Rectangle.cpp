#include "figures/Rectangle.h"

Rectangle::Rectangle(QGraphicsScene* scene,
                     int x,
                     int y,
                     int width,
                     int height,
                     const QPen& pen,
                     FigureType figureType)
    : Quadrilateral(scene, x, y, width, height, pen, figureType)
{
}
