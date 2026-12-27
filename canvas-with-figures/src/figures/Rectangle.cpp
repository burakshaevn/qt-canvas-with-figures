#include "figures/Rectangle.h"

Rectangle::Rectangle() = default;

Rectangle::Rectangle(QGraphicsScene* scene, int x, int y, int w, int h, const QPen& pen, const FigureType& figure_type)
    : Quadrilateral(scene, x, y, w, h, pen, figure_type)
{
    rect_item_ = new QGraphicsRectItem(0, 0, w, h);
    rect_item_->setPen(pen);
    SetFigureType(FigureType::Rectangle);
}

Rectangle::~Rectangle() = default;

void Rectangle::SetSize(const int w, const int h) {
    m_w = w;
    m_h = h;
    if (rect_item_) {
        rect_item_->setRect(0, 0, m_w, m_h);
    }
}

void Rectangle::Show() {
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

void Rectangle::RemoveFromScene() {
    if (rect_item_ && m_scene->items().contains(rect_item_)) {
        m_scene->removeItem(rect_item_);
        delete rect_item_;
        rect_item_ = nullptr;
    }
}

void Rectangle::Rotate(const int degrees) {
    if (!rect_item_) {
        return;
    }

    // Сохраняем текущий угол поворота для возможного восстановления
    qreal previous_rotation = rect_item_->rotation();

    // Применяем поворот
    rect_item_->setRotation(previous_rotation + degrees);

    // Проверяем, не выходит ли объект за границы
    QRectF global_bounds = rect_item_->mapToScene(rect_item_->boundingRect()).boundingRect();
    QRectF m_scenebounds = m_scene->sceneRect();

    if (!m_scenebounds.contains(global_bounds)) {
        // Если выходит за границы, откатываем поворот назад
        rect_item_->setRotation(previous_rotation);
    }
}
