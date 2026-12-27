#ifndef EllipseH
#define EllipseH

#pragma once

#include "Circle.h"

class Ellipse final : public Circle {
public:
    Ellipse();
    Ellipse(QGraphicsScene* scene, int x, int y, int radius_1, int radius_2, const QPen& pen = QPen(QColor(123, 111, 93), 3));
    ~Ellipse();
    void SetSize(const int w, [[maybe_unused]] const int h) override;

    void Rotate(const int degrees) override;
};

#endif // EllipseH
