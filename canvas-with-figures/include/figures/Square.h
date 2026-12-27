#ifndef SQUARE_H
#define SQUARE_H

#include "Quadrilateral.h"

class Square final : public Quadrilateral
{
public:
    Square() = default;
    Square(QGraphicsScene* scene,
           int x,
           int y,
           int width,
           const QPen& pen = FigureStyle::normalPen());
    ~Square() override = default;

    void SetSize(int w, int h) override;
};

#endif // SQUARE_H
