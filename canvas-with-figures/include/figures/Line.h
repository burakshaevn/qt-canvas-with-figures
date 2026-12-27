#ifndef LineH
#define LineH

#pragma once

#include <QGraphicsScene>
#include <QGraphicsLineItem>
#include <QPen>

#include "Figure.h"
#include "Point.h"

class Line : public Figure {
public:
    Line();
    Line(QGraphicsScene* scene, int x1, int y1, int x2, int y2, const QPen& pen = QPen(QColor(123, 111, 93), 3));
    ~Line();
    void SetCoords(const int x, const int y) override;
    void SetSize(const int w, const int h) override;
    void UpdatePoints(const int dx, const int dy) override;
    void Show() override;
    void RemoveFromScene() override;

    int GetX() const override;
    int GetY() const override;

private:
    Point start_; // Начальная точка линии
    Point end_;   // Конечная точка линии
    int m_w;   // Ширина (разница по X)
    int m_h;   // Высота (разница по Y)
    QGraphicsLineItem* Lineitem_;
};

#endif // LineH
