#ifndef LINE_H
#define LINE_H

#include "Figure.h"

#include <QGraphicsLineItem>
#include <QGraphicsScene>

class Line final : public Figure
{
public:
    Line() = default;
    Line(QGraphicsScene* scene,
         int x1,
         int y1,
         int x2,
         int y2,
         const QPen& pen = FigureStyle::normalPen());
    ~Line() override;

    void SetCoords(int x, int y) override;
    void SetSize(int w, int h) override;
    void UpdatePoints(int dx, int dy) override;
    void Show() override;
    void RemoveFromScene() override;
    void Rotate(int degrees) override;
    void SetPen(const QPen& pen, int penWidth) override;
    void SetVisible(bool visible) override;

    [[nodiscard]] int GetX() const override;
    [[nodiscard]] int GetY() const override;

private:
    void SyncItem();

    Point m_start;
    Point m_end;
    QGraphicsLineItem* m_lineItem = nullptr;
};

#endif // LINE_H
