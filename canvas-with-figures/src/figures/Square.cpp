#include "figures/Square.h"

#include <algorithm>

Square::Square(QGraphicsScene* scene, int x, int y, int width, const QPen& pen)
    : Quadrilateral(scene, x, y, width, width, pen, FigureType::Square)
{
}

void Square::SetSize(int w, int h)
{
    const int side = h > 0 ? std::min(w, h) : w;
    Quadrilateral::SetSize(side, side);
}
