#ifndef FIGURE_STYLE_H
#define FIGURE_STYLE_H

#include <QColor>
#include <QPen>

namespace FigureStyle {

inline constexpr int kPenWidth = 2;
inline constexpr int kSelectedPenWidth = 4;

inline QColor normalColor()
{
    return QColor(82, 82, 91);
}

inline QColor selectedColor()
{
    return QColor(79, 70, 229);
}

inline QPen normalPen()
{
    return QPen(normalColor(), kPenWidth);
}

inline QPen selectedPen()
{
    return QPen(selectedColor(), kSelectedPenWidth);
}

} // namespace FigureStyle

#endif // FIGURE_STYLE_H
