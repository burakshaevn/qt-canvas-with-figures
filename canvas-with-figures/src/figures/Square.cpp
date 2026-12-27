#include "figures/Square.h"

Square::Square() = default;

Square::Square(QGraphicsScene* scene, int x, int y, int w, const QPen& pen)
    : Quadrilateral(scene, x, y, w, w, pen, FigureType::Square)
{
    rect_item_ = new QGraphicsRectItem(0, 0, w, w);
    rect_item_->setPen(pen);
    SetFigureType(FigureType::Square);
}

Square::~Square() = default;

void Square::SetSize(const int w, const int h) {
    m_w = w;
    m_h = h;
    if (rect_item_) {
        rect_item_->setRect(0, 0, m_w, m_h);
    }
}

void Square::Show() {
    if (!rect_item_) {
        rect_item_ = new QGraphicsRectItem(0, 0, m_w, m_w);
    }
    if (rect_item_ && !rect_item_->scene()) {
        m_scene->addItem(rect_item_);
    }
    rect_item_->setPos(m_position.GetX(), m_position.GetY());
    rect_item_->setPen(m_pen);
    rect_item_->setVisible(m_isVisible);
}

void Square::RemoveFromScene() {
    if (rect_item_ && m_scene->items().contains(rect_item_)) {
        m_scene->removeItem(rect_item_);
        delete rect_item_;
        rect_item_ = nullptr;
    }
}

void Square::SetVisible(bool visible) {
    m_isVisible = visible;
}
bool Square::GetVisible() const {
    return m_isVisible;
}
