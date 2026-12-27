#ifndef CircleH
#define CircleH

#pragma once

#include "Figure.h"

#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QPen>

class Circle : public Figure {
public:
    Circle();
    Circle(QGraphicsScene *scene,
           int x,
           int y,
           int radius_1,
           int radius_2,
           const QPen &pen = QPen(QColor(123, 111, 93), 3),
           const FigureType &figure_type = FigureType::Ellipse);
    virtual ~Circle();

    void SetSize(const int w, const int h) override;
    void Show() override;
    void RemoveFromScene() override;

protected:
    int m_radius1;
    int m_radius2;

    // Элемент для отображения окружности. Это класс из библиотеки фрейморка Qt, представляющий графический элемент,
    // который рисует окружность на сцене в рамках холста QGraphicsView.
    QGraphicsEllipseItem *m_circleItem;
};

#endif // CircleH
