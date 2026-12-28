#include "DynamicArray.h"

#include <stdexcept>
#include <utility>

DynamicArray::DynamicArray(DynamicArray&& other) noexcept
    : data_(std::move(other.data_))
    , size_(std::exchange(other.size_, 0))
    , capacity_(std::exchange(other.capacity_, 0))
{
}

DynamicArray& DynamicArray::operator=(DynamicArray&& other) noexcept
{
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = std::exchange(other.size_, 0);
        capacity_ = std::exchange(other.capacity_, 0);
    }
    return *this;
}

void DynamicArray::push_back(std::unique_ptr<Figure> figure)
{
    if (!figure) {
        throw std::invalid_argument("Cannot add a null figure");
    }

    if (size_ == capacity_) {
        resize(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    data_[size_++] = std::move(figure);
}

void DynamicArray::erase(std::size_t index)
{
    if (index >= size_) {
        throw std::out_of_range("DynamicArray index out of range");
    }

    data_[index]->RemoveFromScene();
    data_[index].reset();

    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = std::move(data_[i + 1]);
    }
    --size_;
    data_[size_].reset();
}

Figure* DynamicArray::Get(std::size_t index)
{
    return index < size_ ? data_[index].get() : nullptr;
}

const Figure* DynamicArray::Get(std::size_t index) const
{
    return index < size_ ? data_[index].get() : nullptr;
}

void DynamicArray::Iterate(ActionType action, std::size_t index, int dx, int dy)
{
    if (index >= size_) {
        return;
    }

    if (action == ActionType::ERASE || action == ActionType::CLEAR) {
        erase(index);
        return;
    }

    FigurePtr& figure = data_[index];
    switch (action) {
    case ActionType::MOVE:
        figure->MoveTo(dx, dy);
        break;
    case ActionType::SHOW:
        figure->SetVisible(true);
        figure->Show();
        break;
    case ActionType::HIDE:
        figure->SetVisible(false);
        figure->Show();
        break;
    case ActionType::TOGGLE_VISIBLE:
        figure->SetVisible(!figure->GetVisible());
        figure->Show();
        break;
    case ActionType::ERASE:
    case ActionType::CLEAR:
        break;
    }
}

void DynamicArray::IterateAll(ActionType action, int dx, int dy)
{
    if (action == ActionType::ERASE || action == ActionType::CLEAR) {
        while (size_ > 0) {
            erase(size_ - 1);
        }
        return;
    }

    for (std::size_t i = 0; i < size_; ++i) {
        Iterate(action, i, dx, dy);
    }
}

std::size_t DynamicArray::size() const
{
    return size_;
}

bool DynamicArray::empty() const
{
    return size_ == 0;
}

Figure& DynamicArray::at(std::size_t index)
{
    if (index >= size_) {
        throw std::out_of_range("DynamicArray index out of range");
    }
    return *data_[index];
}

const Figure& DynamicArray::at(std::size_t index) const
{
    if (index >= size_) {
        throw std::out_of_range("DynamicArray index out of range");
    }
    return *data_[index];
}

void DynamicArray::resize(std::size_t newCapacity)
{
    if (newCapacity <= capacity_) {
        return;
    }

    auto newData = std::make_unique<FigurePtr[]>(newCapacity);
    for (std::size_t i = 0; i < size_; ++i) {
        newData[i] = std::move(data_[i]);
    }

    data_ = std::move(newData);
    capacity_ = newCapacity;
}
