#include "figures/Figure.h"

Figure::Figure()
    : m_scene(nullptr)
    , m_position({0, 0})
    , m_w(0)
    , m_h(0)
    , m_isVisible(true)
    , m_pen(QPen(QColor(123, 111, 93)))
    , m_figureType(FigureType::NotDefined)
{}

Figure::Figure(QGraphicsScene *scene,
               Point position,
               int w,
               int h,
               const QPen &pen,
               const int m_penwidth,
               const FigureType &figure_type)
    : m_scene(scene)
    , m_position(position)
    , m_w(w)
    , m_h(h)
    , m_isVisible(true)
    , m_pen(pen)
    , m_figureType(figure_type)
{
    // Толщина обводки
    m_pen.setWidth(m_penwidth);
}

Figure::~Figure() = default;

void Figure::MoveTo(const int dx, const int dy) {
    m_position.MoveToX(dx);
    m_position.MoveToY(dy);
    UpdatePoints(dx, dy);
    Show();
}

void Figure::UpdatePoints(const int dx, const int dy) {
    // ...
}

void Figure::Show() {
    // ...
}

void Figure::Rotate(const int degrees) {
    // ...
}

void Figure::SetCoords(const int x, const int y){
    m_position.SetX(x);
    m_position.SetY(y);
}
int Figure::GetX() const{
    return m_position.GetX();
}
int Figure::GetY() const{
    return m_position.GetY();
}

void Figure::SetSize(const int w, const int h) {
    m_w = w;
    m_h = h;
}
int Figure::GetW() const{
    return m_w;
}
int Figure::GetH() const{
    return m_h;
}

void Figure::SetPen(const QPen &pen, const int m_penwidth)
{
    m_pen = pen;
    m_pen.setWidth(m_penwidth);
}
QPen Figure::GetPen() const {
    return m_pen;
}

void Figure::SetVisible(bool visible) {
    m_isVisible = visible;
}
bool Figure::GetVisible() const {
    return m_isVisible;
}

void Figure::SetFigureType(const FigureType& figure_type){
    m_figureType = figure_type;
}
FigureType Figure::GetFigureType() const {
    return m_figureType;
}
