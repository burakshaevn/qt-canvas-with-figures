#include "figures/Trapezoid.h"

Trapezoid::Trapezoid()
    : Quadrilateral()
    , base1_(0)
    , base2_(0)
    , height_(0)
    , Trapezoiditem_(nullptr)
{}

Trapezoid::Trapezoid(QGraphicsScene* scene, int x, int y, int base1, int base2, int height, const QPen& pen, const FigureType& figure_type)
    : Quadrilateral(scene, x, y, base1, height, pen, figure_type), base1_(base1), base2_(base2), height_(height) {
    Trapezoiditem_ = new QGraphicsPolygonItem();
    SetFigureType(FigureType::Trapezoid);
    SetSize(base1, base2, height);
}

Trapezoid::~Trapezoid() {
    if (Trapezoiditem_) {
        delete Trapezoiditem_;
    }
}

void Trapezoid::SetSize(const int base1, const int base2, const int height) {
    base1_ = base1;
    base2_ = base2;
    height_ = height;

    // Создаем полигон для трапеции
    QPolygonF polygon;
    int offset = (base1 - base2) / 2; // Смещение для второго основания

    polygon << QPointF(0, 0)                     // Левый верхний угол
            << QPointF(base1, 0)                 // Правый верхний угол
            << QPointF(base1 - offset, height)   // Правый нижний угол
            << QPointF(offset, height);          // Левый нижний угол

    if (Trapezoiditem_) {
        Trapezoiditem_->setPolygon(polygon);
    }
}

void Trapezoid::Show() {
    if (!Trapezoiditem_) {
        Trapezoiditem_ = new QGraphicsPolygonItem();
        SetSize(base1_, base2_, height_); // Инициализация формы трапеции
    }
    if (Trapezoiditem_ && !Trapezoiditem_->scene()) {
        m_scene->addItem(Trapezoiditem_);
    }
    Trapezoiditem_->setPos(m_position.GetX(), m_position.GetY());
    Trapezoiditem_->setPen(m_pen);
    Trapezoiditem_->setVisible(m_isVisible);
}

void Trapezoid::RemoveFromScene() {
    if (Trapezoiditem_ && m_scene->items().contains(Trapezoiditem_)) {
        m_scene->removeItem(Trapezoiditem_);
        delete Trapezoiditem_;
        Trapezoiditem_ = nullptr;
    }
}

void Trapezoid::Rotate(const int degrees) {
    if (!Trapezoiditem_) {
        return;
    }

    // Сохраняем текущий угол поворота для возможного восстановления
    qreal previous_rotation = Trapezoiditem_->rotation();

    // Применяем поворот
    Trapezoiditem_->setRotation(previous_rotation + degrees);

    // Проверяем, не выходит ли объект за границы
    QRectF global_bounds = Trapezoiditem_->mapToScene(Trapezoiditem_->boundingRect()).boundingRect();
    QRectF m_scenebounds = m_scene->sceneRect();

    if (!m_scenebounds.contains(global_bounds)) {
        // Если выходит за границы, откатываем поворот назад
        Trapezoiditem_->setRotation(previous_rotation);
    }
}
