#ifndef FIGURE_CONTAINER_H
#define FIGURE_CONTAINER_H

#include "figures/Figure.h"

#include <cstddef>
#include <memory>

class FigureContainer
{
public:
    virtual ~FigureContainer() = default;

    virtual void push_back(std::unique_ptr<Figure> figure) = 0;
    virtual void erase(std::size_t index) = 0;

    virtual Figure* Get(std::size_t index) = 0;
    virtual const Figure* Get(std::size_t index) const = 0;

    virtual void Iterate(ActionType action, std::size_t index, int dx = 0, int dy = 0) = 0;
    virtual void IterateAll(ActionType action, int dx = 0, int dy = 0) = 0;

    void Iterate(ActionType action) { IterateAll(action); }

    [[nodiscard]] virtual std::size_t size() const = 0;
    [[nodiscard]] virtual bool empty() const = 0;

    virtual Figure& at(std::size_t index) = 0;
    virtual const Figure& at(std::size_t index) const = 0;
};

#endif // FIGURE_CONTAINER_H
