#ifndef DYNAMIC_LIST_H
#define DYNAMIC_LIST_H

#include "FigureContainer.h"

#include <cstddef>
#include <memory>
#include <utility>

class DynamicList final : public FigureContainer
{
public:
    DynamicList() = default;
    ~DynamicList() override;

    DynamicList(const DynamicList&) = delete;
    DynamicList& operator=(const DynamicList&) = delete;
    DynamicList(DynamicList&& other) noexcept;
    DynamicList& operator=(DynamicList&& other) noexcept;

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
    struct Node {
        explicit Node(std::unique_ptr<Figure> figure)
            : figure(std::move(figure))
        {
        }

        std::unique_ptr<Figure> figure;
        std::unique_ptr<Node> next;
    };

    std::unique_ptr<Node> head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

    Node* GetNode(std::size_t index);
    const Node* GetNode(std::size_t index) const;
    void clearNodes() noexcept;
};

#endif // DYNAMIC_LIST_H
