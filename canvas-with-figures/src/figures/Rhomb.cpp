#include "figures/Rhomb.h"

Rhomb::Rhomb()
    : Quadrilateral()
    , side_(0)
    , height_(0)
    , Rhombitem_(nullptr)
{}

Rhomb::Rhomb(QGraphicsScene* scene, int x, int y, int side, int height, const QPen& pen, const FigureType& figure_type)
    : Quadrilateral(scene, x, y, side, height, pen, figure_type), side_(side), height_(height) {
    Rhombitem_ = new QGraphicsPolygonItem();
    SetFigureType(FigureType::Rhomb);
    SetSize(side, height);
}

Rhomb::~Rhomb() {
    if (Rhombitem_) {
        delete Rhombitem_;
    }
}

void Rhomb::SetSize(const int side, const int height) {
    side_ = side;
    height_ = height;

    // Создаем полигон для ромба
    QPolygonF polygon;
    int half_width = side / 2; // Половина ширины ромба

    polygon << QPointF(half_width, 0)                     // Верхняя точка
            << QPointF(side, height / 2)                 // Правая точка
            << QPointF(half_width, height)               // Нижняя точка
            << QPointF(0, height / 2);                   // Левая точка

    if (Rhombitem_) {
        Rhombitem_->setPolygon(polygon);
    }
}

void Rhomb::Show() {
    if (!Rhombitem_) {
        Rhombitem_ = new QGraphicsPolygonItem();
        SetSize(side_, height_); // Инициализация формы ромба
    }
    if (Rhombitem_ && !Rhombitem_->scene()) {
        m_scene->addItem(Rhombitem_);
    }
    Rhombitem_->setPos(m_position.GetX(), m_position.GetY());
    Rhombitem_->setPen(m_pen);
    Rhombitem_->setVisible(m_isVisible);
}

void Rhomb::RemoveFromScene() {
    if (Rhombitem_ && m_scene->items().contains(Rhombitem_)) {
        m_scene->removeItem(Rhombitem_);
        delete Rhombitem_;
        Rhombitem_ = nullptr;
    }
}

void Rhomb::Rotate(const int degrees) {
    if (!Rhombitem_) {
        return;
    }

    // Сохраняем текущий угол поворота для возможного восстановления
    qreal previous_rotation = Rhombitem_->rotation();

    // Применяем поворот
    Rhombitem_->setRotation(previous_rotation + degrees);

    // Проверяем, не выходит ли объект за границы
    QRectF global_bounds = Rhombitem_->mapToScene(Rhombitem_->boundingRect()).boundingRect();
    QRectF m_scenebounds = m_scene->sceneRect();

    if (!m_scenebounds.contains(global_bounds)) {
        // Если выходит за границы, откатываем поворот назад
        Rhombitem_->setRotation(previous_rotation);
    }
}
