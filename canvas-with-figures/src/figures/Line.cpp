#include "figures/Line.h"

Line::Line()
    : Figure(nullptr, Point(0, 0), 0, 0)
    , start_(0, 0)
    , end_(0, 0)
    , m_w(0)
    , m_h(0)
    , Lineitem_(nullptr)
{}

Line::Line(QGraphicsScene* scene, int x1, int y1, int x2, int y2, const QPen& pen)
    : Figure(scene, Point(x1, y1), x2 - x1, y2 - y1, pen)
    , start_(x1, y1)
    , end_(x2, y2)
    , m_w(x2 - x1)
    , m_h(y2 - y1)
{
    Lineitem_ = new QGraphicsLineItem(x1, y1, x2, y2);
    Lineitem_->setPen(GetPen());
    SetFigureType(FigureType::Line);
}

Line::~Line() = default;

void Line::SetCoords(const int x, const int y) {
    start_.SetX(x);
    start_.SetY(y);
    end_.SetX(x);
    end_.SetY(y);
}

void Line::SetSize(const int w, const int h) {
    end_.SetX(start_.GetX() + w);
    end_.SetY(start_.GetY() + h);
    m_w = w;
    m_h = h;

    if (Lineitem_) {
        Lineitem_->setLine(start_.GetX(), start_.GetY(), end_.GetX(), end_.GetY());
    }
}

void Line::UpdatePoints(const int dx, const int dy){
    start_.MoveToX(dx);
    start_.MoveToY(dy);
    end_.MoveToX(dx);
    end_.MoveToY(dy);
}

void Line::Show() {
    if (!Lineitem_) {
        Lineitem_ = new QGraphicsLineItem(start_.GetX(), start_.GetY(), end_.GetX(), end_.GetY());
        Lineitem_->setPen(GetPen());
        m_scene->addItem(Lineitem_);
    }
    else if (!Lineitem_->scene()) {
        m_scene->addItem(Lineitem_);
    }
    else {
        Lineitem_->setLine(start_.GetX(), start_.GetY(), end_.GetX(), end_.GetY());
    }

    Lineitem_->setPen(GetPen());
    Lineitem_->setVisible(m_isVisible);
}

void Line::RemoveFromScene() {
    if (Lineitem_ && m_scene->items().contains(Lineitem_)) {
        m_scene->removeItem(Lineitem_);
        delete Lineitem_;
        Lineitem_ = nullptr;
    }
}

int Line::GetX() const {
    return start_.GetX();
}

int Line::GetY() const {
    return start_.GetY();
}
