#include "DynamicList.h"

#include <stdexcept>
#include <utility>

DynamicList::~DynamicList()
{
    clearNodes();
}

DynamicList::DynamicList(DynamicList&& other) noexcept
    : head_(std::move(other.head_))
    , tail_(std::exchange(other.tail_, nullptr))
    , size_(std::exchange(other.size_, 0))
{
}

DynamicList& DynamicList::operator=(DynamicList&& other) noexcept
{
    if (this != &other) {
        clearNodes();
        head_ = std::move(other.head_);
        tail_ = std::exchange(other.tail_, nullptr);
        size_ = std::exchange(other.size_, 0);
    }
    return *this;
}

void DynamicList::push_back(std::unique_ptr<Figure> figure)
{
    if (!figure) {
        throw std::invalid_argument("Cannot add a null figure");
    }

    auto node = std::make_unique<Node>(std::move(figure));
    if (!tail_) {
        head_ = std::move(node);
        tail_ = head_.get();
    } else {
        tail_->next = std::move(node);
        tail_ = tail_->next.get();
    }
    ++size_;
}

void DynamicList::erase(std::size_t index)
{
    if (index >= size_) {
        throw std::out_of_range("DynamicList index out of range");
    }

    if (index == 0) {
        head_->figure->RemoveFromScene();
        head_ = std::move(head_->next);
        if (!head_) {
            tail_ = nullptr;
        }
    } else {
        Node* previous = GetNode(index - 1);
        Node* removed = previous->next.get();
        removed->figure->RemoveFromScene();
        previous->next = std::move(removed->next);
        if (!previous->next) {
            tail_ = previous;
        }
    }
    --size_;
}

Figure* DynamicList::Get(std::size_t index)
{
    Node* node = GetNode(index);
    return node ? node->figure.get() : nullptr;
}

const Figure* DynamicList::Get(std::size_t index) const
{
    const Node* node = GetNode(index);
    return node ? node->figure.get() : nullptr;
}

void DynamicList::Iterate(ActionType action, std::size_t index, int dx, int dy)
{
    if (index >= size_) {
        return;
    }

    if (action == ActionType::ERASE || action == ActionType::CLEAR) {
        erase(index);
        return;
    }

    Node* node = GetNode(index);
    switch (action) {
    case ActionType::MOVE:
        node->figure->MoveTo(dx, dy);
        break;
    case ActionType::SHOW:
        node->figure->SetVisible(true);
        node->figure->Show();
        break;
    case ActionType::HIDE:
        node->figure->SetVisible(false);
        node->figure->Show();
        break;
    case ActionType::TOGGLE_VISIBLE:
        node->figure->SetVisible(!node->figure->GetVisible());
        node->figure->Show();
        break;
    case ActionType::ERASE:
    case ActionType::CLEAR:
        break;
    }
}

void DynamicList::IterateAll(ActionType action, int dx, int dy)
{
    if (action == ActionType::ERASE || action == ActionType::CLEAR) {
        clearNodes();
        return;
    }

    std::size_t index = 0;
    for (Node* node = head_.get(); node; node = node->next.get(), ++index) {
        Iterate(action, index, dx, dy);
    }
}

std::size_t DynamicList::size() const
{
    return size_;
}

bool DynamicList::empty() const
{
    return size_ == 0;
}

Figure& DynamicList::at(std::size_t index)
{
    Node* node = GetNode(index);
    if (!node) {
        throw std::out_of_range("DynamicList index out of range");
    }
    return *node->figure;
}

const Figure& DynamicList::at(std::size_t index) const
{
    const Node* node = GetNode(index);
    if (!node) {
        throw std::out_of_range("DynamicList index out of range");
    }
    return *node->figure;
}

DynamicList::Node* DynamicList::GetNode(std::size_t index)
{
    if (index >= size_) {
        return nullptr;
    }

    Node* current = head_.get();
    for (std::size_t i = 0; i < index; ++i) {
        current = current->next.get();
    }
    return current;
}

const DynamicList::Node* DynamicList::GetNode(std::size_t index) const
{
    if (index >= size_) {
        return nullptr;
    }

    const Node* current = head_.get();
    for (std::size_t i = 0; i < index; ++i) {
        current = current->next.get();
    }
    return current;
}

void DynamicList::clearNodes() noexcept
{
    while (head_) {
        head_ = std::move(head_->next);
    }
    tail_ = nullptr;
    size_ = 0;
}
