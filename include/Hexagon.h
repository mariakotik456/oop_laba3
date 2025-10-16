#ifndef HEXAGON_H
#define HEXAGON_H

#include "Figure.h"

class Hexagon : public Figure
{
public:
    Hexagon() = default;
    Hexagon(const std::vector<Point> &vertices);

    Point center() const override;
    double area() const override;
    void print(std::ostream &os) const override;
    void read(std::istream &is) override;
    bool operator==(const Figure &other) const override;

    Hexagon(const Hexagon &other);
    Hexagon(Hexagon &&other) noexcept;
    Hexagon &operator=(const Hexagon &other);
    Hexagon &operator=(Hexagon &&other) noexcept;
};

#endif