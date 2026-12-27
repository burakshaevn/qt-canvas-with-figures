#ifndef RING_H
#define RING_H

#include "Circle.h"

class Ring final : public Figure
{
public:
    Ring() = default;
    Ring(QGraphicsScene* scene,
         int x,
         int y,
         int outerRadius,
         int innerRadius,
         const QPen& pen = FigureStyle::normalPen());

    void SetCoords(int x, int y) override;
    void SetSize(int w, int h) override;
    void UpdatePoints(int dx, int dy) override;
    void Show() override;
    void RemoveFromScene() override;
    void SetPen(const QPen& pen, int penWidth) override;
    void SetVisible(bool visible) override;

    [[nodiscard]] int GetX() const override;
    [[nodiscard]] int GetY() const override;
    [[nodiscard]] int GetW() const override;
    [[nodiscard]] int GetH() const override;
    [[nodiscard]] bool GetVisible() const override;

private:
    void UpdateInnerPosition();

    Circle m_outerCircle;
    Circle m_innerCircle;
};

#endif // RING_H
