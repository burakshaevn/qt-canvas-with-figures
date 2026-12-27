#ifndef FIGURE_STYLE_H
#define FIGURE_STYLE_H

#include <QColor>
#include <QPen>

namespace FigureStyle {

inline constexpr int kPenWidth = 3;
inline constexpr int kSelectedPenWidth = 5;

inline QColor normalColor()
{
    return QColor(123, 111, 93);
}

inline QColor selectedColor()
{
    return QColor(233, 160, 0);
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
