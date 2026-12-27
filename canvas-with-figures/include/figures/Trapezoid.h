#ifndef TrapezoidH
#define TrapezoidH

#include "Quadrilateral.h"
#include <QGraphicsPolygonItem>

class Trapezoid : public Quadrilateral {
public:
    Trapezoid();
    Trapezoid(QGraphicsScene* scene, int x, int y, int base1, int base2, int height, const QPen& pen = QPen(QColor(123, 111, 93), 3), const FigureType& figure_type = FigureType::Trapezoid);
    virtual ~Trapezoid();

    // void MoveTo(const int dx, const int dy) override;
    void SetSize(const int base1, const int base2, const int height);
    void Show() override;
    void RemoveFromScene() override;

    void Rotate(const int degrees) override;

protected:
    QGraphicsPolygonItem* Trapezoiditem_;
    int base1_;  // Длина первого основания
    int base2_;  // Длина второго основания
    int height_; // Высота трапеции
};

#endif // TrapezoidH
