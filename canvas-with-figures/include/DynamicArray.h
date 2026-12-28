#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "FigureContainer.h"

#include <cstddef>
#include <memory>

class DynamicArray final : public FigureContainer
{
public:
    DynamicArray() = default;
    ~DynamicArray() override = default;

    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;
    DynamicArray(DynamicArray&& other) noexcept;
    DynamicArray& operator=(DynamicArray&& other) noexcept;

    void push_back(std::unique_ptr<Figure> figure) override;
    void erase(std::size_t index) override;

    Figure* Get(std::size_t index) override;
    const Figure* Get(std::size_t index) const override;

    using FigureContainer::Iterate;

    void Iterate(ActionType action, std::size_t index, int dx = 0, int dy = 0) override;
    void IterateAll(ActionType action, int dx = 0, int dy = 0) override;

    [[nodiscard]] std::size_t size() const override;
    [[nodiscard]] bool empty() const override;

    Figure& at(std::size_t index) override;
    const Figure& at(std::size_t index) const override;

private:
    using FigurePtr = std::unique_ptr<Figure>;

    std::unique_ptr<FigurePtr[]> data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void resize(std::size_t newCapacity);
};

#endif // DYNAMIC_ARRAY_H
