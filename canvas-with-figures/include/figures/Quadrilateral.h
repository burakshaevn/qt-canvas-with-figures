#ifndef QUADRILATERAL_H
#define QUADRILATERAL_H

#include "Figure.h"

#include <QGraphicsRectItem>
#include <QGraphicsScene>

class Quadrilateral : public Figure
{
public:
    Quadrilateral() = default;
    Quadrilateral(QGraphicsScene* scene,
                  int x,
                  int y,
                  int width,
                  int height,
                  const QPen& pen = FigureStyle::normalPen(),
                  FigureType figureType = FigureType::Quadrilateral);
    ~Quadrilateral() override;

    void Show() override;
    void RemoveFromScene() override;
    void Rotate(int degrees) override;
    void SetCoords(int x, int y) override;
    void SetSize(int w, int h) override;
    void SetPen(const QPen& pen, int penWidth) override;
    void SetVisible(bool visible) override;

protected:
    void SyncItem();

    QGraphicsRectItem* m_rectItem = nullptr;
};

#endif // QUADRILATERAL_H
