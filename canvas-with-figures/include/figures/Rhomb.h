#ifndef RhombH
#define RhombH

#include "Quadrilateral.h"
#include <QGraphicsPolygonItem>

class Rhomb : public Quadrilateral {
public:
    Rhomb();
    Rhomb(QGraphicsScene* scene, int x, int y, int side, int height, const QPen& pen = QPen(QColor(123, 111, 93), 3), const FigureType& figure_type = FigureType::Rhomb);
    ~Rhomb();

    void SetSize(const int side, const int height) override;
    void Show() override;
    void RemoveFromScene() override;

    void Rotate(const int degrees) override;

protected:
    QGraphicsPolygonItem* Rhombitem_;
    int side_;  // Длина стороны ромба
    int height_; // Высота ромба
};

#endif // RhombH
