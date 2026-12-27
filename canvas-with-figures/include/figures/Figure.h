#ifndef FIGURE_H
#define FIGURE_H

#include "Point.h"

#include <QGraphicsGridLayout>
#include <QPen>
#include <QMessageBox>

enum class FigureType {
    NotDefined,
    Ellipse,
    Circle,
    Rectangle,
    Square,
    Line,
    Ring,
    House,
    Trapezoid,
    Rhomb,
    Quadrilateral,
    AllFigures
};

enum class ActionType {
    MOVE,
    SHOW,
    HIDE,
    ERASE,
    CLEAR
};

class Figure {
public:
    Figure();
    Figure(QGraphicsScene *scene,
           Point position,
           int w,
           int h,
           const QPen &pen = QPen(QColor(123, 111, 93), 3),
           const int m_penwidth = 3,
           const FigureType &figure_type = FigureType::NotDefined);

    ~Figure();

    void MoveTo(const int dx, const int dy);

    // Чисто виртуальные методы, которые обязан реализовать каждый наследник Figure
    // Чисто виртуальные методы это которые имеют вид virtual ... =0
    virtual void RemoveFromScene() = 0;

    // Обычные виртуальные методы, которые имеют свою реализацию, но
    // классы наследники могут её как переопределять, так и оставить такой, какой она написана в базовом классе.
    // Если класс наследник не переопределил реализацию обычной функции virtual (которая без =0),
    // то он будет использовать определение метода из базового класса
    virtual void UpdatePoints(const int dx, const int dy);
    virtual void Show();
    virtual void Rotate(const int degrees);

    virtual void SetCoords(const int x, const int y);
    virtual int GetX() const;
    virtual int GetY() const;

    virtual void SetSize(const int w, const int h);
    virtual int GetW() const;
    virtual int GetH() const;

    // Pen отвечает за цвет и толщину обводки фигуры.
    // Эти методы мы позволяем переопределить потому что, например, House состоит из нескольких фигур: линия и квдарат,
    // или, например, Circle состоит из двух окружностей разных размеров.
    // Поэтому, чтобы задать им нужную обводку, нужно обработать каждую фигуру,
    // которая входит в композицию. Поэтому сделать «общую» реализацию здесь нельзя,
    // нужно каждому классу свою реализацию этих методов
    virtual void SetPen(const QPen &pen, const int m_penwidth);
    virtual QPen GetPen() const;

    virtual void SetVisible(bool visible);
    virtual bool GetVisible() const;

    void SetFigureType(const FigureType& figure_type);
    FigureType GetFigureType() const;

protected:
    Point m_position;
    int m_w;
    int m_h;
    bool m_isVisible;
    QPen m_pen;
    FigureType m_figureType;

    // Указатель на сцену, где будет расположена фигура
    QGraphicsScene *m_scene;
};

#endif // FIGURE_H
