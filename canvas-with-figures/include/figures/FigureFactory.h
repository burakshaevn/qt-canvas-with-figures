#ifndef FIGURE_FACTORY_H
#define FIGURE_FACTORY_H

#include "Figure.h"

#include <QGraphicsScene>
#include <QString>

#include <memory>
#include <vector>

namespace FigureFactory {

[[nodiscard]] const std::vector<FigureType>& availableTypes();
[[nodiscard]] QString typeName(FigureType type);

[[nodiscard]] std::unique_ptr<Figure> create(FigureType type,
                                             QGraphicsScene* scene,
                                             int x,
                                             int y,
                                             int w,
                                             int h);

} // namespace FigureFactory

#endif // FIGURE_FACTORY_H
