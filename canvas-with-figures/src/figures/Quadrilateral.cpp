#include "figures/Quadrilateral.h"

Quadrilateral::Quadrilateral()
    : Figure(), rect_item_(nullptr) {}

Quadrilateral::Quadrilateral(QGraphicsScene* scene, int x, int y, int w, int h, const QPen& pen, const FigureType& figure_type)
    : Figure(scene, {x, y}, w, h, pen, 3, figure_type)
{
    rect_item_ = new QGraphicsRectItem(0, 0, w, h);
    rect_item_->setPen(pen);
    SetFigureType(figure_type);
}

Quadrilateral::~Quadrilateral() {
    if (rect_item_) {
        delete rect_item_;
    }
}

// void Quadrilateral::MoveTo(const int dx, const int dy) {
//     m_position.MoveToX(dx);
//     m_position.MoveToY(dy);
//     if (rect_item_) {
//         rect_item_->setPos(m_position.GetX(), m_position.GetY());
//     }
// }

void Quadrilateral::Show() {
    if (!rect_item_) {
        rect_item_ = new QGraphicsRectItem(0, 0, m_w, m_h);
    }
    if (rect_item_ && !rect_item_->scene()) {
        m_scene->addItem(rect_item_);
    }
    rect_item_->setPos(m_position.GetX(), m_position.GetY());
    rect_item_->setPen(m_pen);
    rect_item_->setVisible(m_isVisible);
}

void Quadrilateral::RemoveFromScene() {
    if (rect_item_ && m_scene->items().contains(rect_item_)) {
        m_scene->removeItem(rect_item_);
        delete rect_item_;
        rect_item_ = nullptr;
    }
}

void Quadrilateral::SetVisible(bool visible) {
    m_isVisible = visible;
    if (rect_item_) {
        rect_item_->setVisible(visible);
    }
}

bool Quadrilateral::GetVisible() const {
    return m_isVisible;
}

void Quadrilateral::Rotate(const int degrees) {
    if (!rect_item_) return;

    qreal previous_rotation = rect_item_->rotation();
    rect_item_->setRotation(previous_rotation + degrees);

    QRectF global_bounds = rect_item_->mapToScene(rect_item_->boundingRect()).boundingRect();
    QRectF m_scenebounds = m_scene->sceneRect();

    if (!m_scenebounds.contains(global_bounds)) {
        rect_item_->setRotation(previous_rotation);
    }
}

void Quadrilateral::SetCoords(const int x, const int y) {
    m_position.SetX(x);
    m_position.SetY(y);
}

int Quadrilateral::GetX() const {
    return m_position.GetX();
}

int Quadrilateral::GetY() const {
    return m_position.GetY();
}

void Quadrilateral::SetSize(const int w, const int h) {
    m_w = w;
    m_h = h;
    if (rect_item_) {
        rect_item_->setRect(0, 0, m_w, m_h);
    }
}

int Quadrilateral::GetW() const {
    return m_w;
}

int Quadrilateral::GetH() const {
    return m_h;
}

void Quadrilateral::SetPen(const QPen& pen, const int m_penwidth) {
    m_pen = pen;
    m_pen.setWidth(m_penwidth);
    if (rect_item_) {
        rect_item_->setPen(m_pen);
    }
}

QPen Quadrilateral::GetPen() const {
    return m_pen;
}
