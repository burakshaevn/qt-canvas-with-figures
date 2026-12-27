#include "figures/Ellipse.h"

Ellipse::Ellipse() = default;

Ellipse::Ellipse(QGraphicsScene* scene, int x, int y, int radius_1, int radius_2, const QPen& pen)
    : Circle(scene, x, y, radius_1, radius_2, pen, FigureType::Ellipse)
{
    // Устанавливаем только один радиус в оба радиуса, так как это круг (один диаметр)
    m_radius1 = radius_1;
    m_radius2 = radius_2;
    if (!m_circleItem) {
        m_circleItem = new QGraphicsEllipseItem(0, 0, radius_1 * 2, radius_2 * 2);
    }
    m_circleItem->setPen(pen);
    SetFigureType(FigureType::Ellipse);
}

Ellipse::~Ellipse() = default;

void Ellipse::SetSize(const int w, [[maybe_unused]] const int h) {
    m_w = m_radius1 = w / 2;
    m_h = m_radius2 = h / 2;
    if (m_circleItem) {
        m_circleItem->setRect(m_circleItem->rect().x(),
                              m_circleItem->rect().y(),
                              m_radius1 * 2,
                              m_radius2 * 2);
    }
}

void Ellipse::Rotate(int degrees) {
    if (!m_circleItem) {
        return;
    }

    // Сохраняем текущий угол поворота для возможного восстановления
    qreal previous_rotation = m_circleItem->rotation();

    // Применяем поворот
    m_circleItem->setRotation(previous_rotation + degrees);

    // Проверяем, не выходит ли объект за границы
    QRectF global_bounds = m_circleItem->mapToScene(m_circleItem->boundingRect()).boundingRect();
    QRectF m_scenebounds = m_scene->sceneRect();

    if (!m_scenebounds.contains(global_bounds)) {
        // Если выходит за границы, откатываем поворот назад
        m_circleItem->setRotation(previous_rotation);
    }
}
