#ifndef FIGURE_H
#define FIGURE_H

#include "FigureStyle.h"
#include "Point.h"

#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QPen>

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
    TOGGLE_VISIBLE,
    ERASE,
    CLEAR
};

class Figure
{
public:
    Figure();
    Figure(QGraphicsScene* scene,
           Point position,
           int w,
           int h,
           const QPen& pen = FigureStyle::normalPen(),
           int penWidth = FigureStyle::kPenWidth,
           FigureType figureType = FigureType::NotDefined);
    virtual ~Figure();

    Figure(const Figure&) = delete;
    Figure& operator=(const Figure&) = delete;
    Figure(Figure&&) = delete;
    Figure& operator=(Figure&&) = delete;

    void MoveTo(int dx, int dy);

    virtual void RemoveFromScene() = 0;
    virtual void UpdatePoints(int dx, int dy);
    virtual void Show() = 0;
    virtual void Rotate(int degrees);

    virtual void SetCoords(int x, int y);
    [[nodiscard]] virtual int GetX() const;
    [[nodiscard]] virtual int GetY() const;

    virtual void SetSize(int w, int h);
    [[nodiscard]] virtual int GetW() const;
    [[nodiscard]] virtual int GetH() const;

    virtual void SetPen(const QPen& pen, int penWidth);
    [[nodiscard]] virtual QPen GetPen() const;

    virtual void SetVisible(bool visible);
    [[nodiscard]] virtual bool GetVisible() const;

    void SetFigureType(FigureType figureType);
    [[nodiscard]] FigureType GetFigureType() const;

protected:
    void RotateItem(QGraphicsItem* item, int degrees);

    template<typename T>
    static void DeleteItem(T*& item)
    {
        if (!item) {
            return;
        }
        if (item->scene()) {
            item->scene()->removeItem(item);
        }
        delete item;
        item = nullptr;
    }

    QGraphicsScene* m_scene = nullptr;
    Point m_position;
    int m_w = 0;
    int m_h = 0;
    bool m_isVisible = true;
    QPen m_pen = FigureStyle::normalPen();
    FigureType m_figureType = FigureType::NotDefined;
};

#endif // FIGURE_H
