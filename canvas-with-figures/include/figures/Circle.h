#ifndef CIRCLE_H
#define CIRCLE_H

#include "Figure.h"

#include <QGraphicsEllipseItem>
#include <QGraphicsScene>

class Circle : public Figure
{
public:
    Circle() = default;
    Circle(QGraphicsScene* scene,
           int x,
           int y,
           int radius1,
           int radius2,
           const QPen& pen = FigureStyle::normalPen(),
           FigureType figureType = FigureType::Circle);
    ~Circle() override;

    void SetSize(int w, int h) override;
    void Show() override;
    void RemoveFromScene() override;
    void Rotate(int degrees) override;
    void SetPen(const QPen& pen, int penWidth) override;
    void SetVisible(bool visible) override;

protected:
    void SyncItem();

    QGraphicsEllipseItem* m_circleItem = nullptr;
};

#endif // CIRCLE_H
