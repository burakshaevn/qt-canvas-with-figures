#ifndef HOUSE_H
#define HOUSE_H

#include "Line.h"
#include "Square.h"

class House final : public Figure
{
public:
    House() = default;
    House(QGraphicsScene* scene,
          int x,
          int y,
          int size,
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
    void UpdateGeometry();

    Square m_base;
    Line m_roofLeft;
    Line m_roofRight;
    Line m_roofBottom;
    int m_roofHeight = 0;
};

#endif // HOUSE_H
