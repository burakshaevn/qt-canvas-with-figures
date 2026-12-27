#ifndef QuadrilateralH
#define QuadrilateralH

#include "Figure.h"
#include <QGraphicsRectItem>
#include <QGraphicsScene>

class Quadrilateral : public Figure {
public:
    Quadrilateral();
    Quadrilateral(QGraphicsScene* scene, int x, int y, int width, int height,
                  const QPen& pen = QPen(QColor("#7b6f5d")),
                  const FigureType& figure_type = FigureType::Quadrilateral);
    ~Quadrilateral();

    // Реализация виртуальных методов
    void Show() override;
    void RemoveFromScene() override;
    void SetVisible(bool visible) override;
    bool GetVisible() const override;

    void Rotate(const int degrees) override;

    void SetCoords(const int x, const int y) override;
    int GetX() const override;
    int GetY() const override;

    void SetSize(const int w, const int h) override;
    int GetW() const override;
    int GetH() const override;

    void SetPen(const QPen& pen, const int m_penwidth) override;
    QPen GetPen() const override;

protected:
    QGraphicsRectItem* rect_item_;
};

#endif // QuadrilateralH
