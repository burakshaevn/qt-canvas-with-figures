#ifndef POINT_H
#define POINT_H

class Point
{
public:
    Point(int x = 0, int y = 0) noexcept
        : x_(x)
        , y_(y)
    {
    }

    [[nodiscard]] int GetX() const noexcept { return x_; }
    [[nodiscard]] int GetY() const noexcept { return y_; }

    void SetX(int x) noexcept { x_ = x; }
    void SetY(int y) noexcept { y_ = y; }

    void MoveToX(int dx) noexcept { x_ += dx; }
    void MoveToY(int dy) noexcept { y_ += dy; }

private:
    int x_;
    int y_;
};

#endif // POINT_H
