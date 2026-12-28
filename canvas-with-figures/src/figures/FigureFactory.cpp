#include "figures/FigureFactory.h"

#include "figures/Circle.h"
#include "figures/Ellipse.h"
#include "figures/House.h"
#include "figures/Line.h"
#include "figures/Quadrilateral.h"
#include "figures/Rectangle.h"
#include "figures/Rhomb.h"
#include "figures/Ring.h"
#include "figures/Square.h"
#include "figures/Trapezoid.h"

#include <algorithm>
#include <stdexcept>

namespace FigureFactory {

const std::vector<FigureType>& availableTypes()
{
    static const std::vector<FigureType> types = {
        FigureType::Ellipse,
        FigureType::Circle,
        FigureType::Rectangle,
        FigureType::Square,
        FigureType::Line,
        FigureType::Ring,
        FigureType::House,
        FigureType::Trapezoid,
        FigureType::Rhomb,
        FigureType::Quadrilateral,
    };
    return types;
}

QString typeName(FigureType type)
{
    switch (type) {
    case FigureType::Ellipse:
        return QStringLiteral("Эллипс");
    case FigureType::Circle:
        return QStringLiteral("Окружность");
    case FigureType::Rectangle:
        return QStringLiteral("Прямоугольник");
    case FigureType::Square:
        return QStringLiteral("Квадрат");
    case FigureType::Line:
        return QStringLiteral("Линия");
    case FigureType::Ring:
        return QStringLiteral("Кольцо");
    case FigureType::House:
        return QStringLiteral("Дом");
    case FigureType::Trapezoid:
        return QStringLiteral("Трапеция");
    case FigureType::Rhomb:
        return QStringLiteral("Ромб");
    case FigureType::Quadrilateral:
        return QStringLiteral("Четырёхугольник");
    case FigureType::AllFigures:
        return QStringLiteral("Все типы");
    case FigureType::NotDefined:
        break;
    }
    return QStringLiteral("Неизвестный тип");
}

std::unique_ptr<Figure> create(FigureType type,
                               QGraphicsScene* scene,
                               int x,
                               int y,
                               int w,
                               int h)
{
    if (!scene) {
        throw std::invalid_argument("A graphics scene is required");
    }
    if (w <= 0 || h <= 0) {
        throw std::invalid_argument("Figure dimensions must be positive");
    }

    switch (type) {
    case FigureType::Ellipse:
        return std::make_unique<Ellipse>(scene, x, y, w / 2, h / 2);
    case FigureType::Circle: {
        const int diameter = std::min(w, h);
        return std::make_unique<Circle>(scene, x, y, diameter / 2, diameter / 2);
    }
    case FigureType::Rectangle:
        return std::make_unique<Rectangle>(scene, x, y, w, h);
    case FigureType::Square: {
        const int side = std::min(w, h);
        return std::make_unique<Square>(scene, x, y, side);
    }
    case FigureType::Line:
        return std::make_unique<Line>(scene, x, y, x + w, y + h);
    case FigureType::Ring: {
        const int outerRadius = std::min(w, h) / 2;
        return std::make_unique<Ring>(scene, x, y, outerRadius, outerRadius / 2);
    }
    case FigureType::House: {
        const int size = std::max(1, std::min(w, (h * 2) / 3));
        return std::make_unique<House>(scene, x, y, size);
    }
    case FigureType::Trapezoid:
        return std::make_unique<Trapezoid>(scene, x, y, w, w / 2, h);
    case FigureType::Rhomb:
        return std::make_unique<Rhomb>(scene, x, y, w, h);
    case FigureType::Quadrilateral:
        return std::make_unique<Quadrilateral>(scene, x, y, w, h);
    case FigureType::NotDefined:
    case FigureType::AllFigures:
        break;
    }

    throw std::invalid_argument("Unsupported figure type");
}

} // namespace FigureFactory
