#ifndef PENTAGON_H
#define PENTAGON_H

#include "Figure.h"

class Pentagon : public Figure
{
public:
    Pentagon() = default;
    Pentagon(const std::vector<Point> &vertices);

    Point center() const override;
    double area() const override;
    void print(std::ostream &os) const override;
    void read(std::istream &is) override;
    bool operator==(const Figure &other) const override;

    Pentagon(const Pentagon &other);
    Pentagon(Pentagon &&other) noexcept;
    Pentagon &operator=(const Pentagon &other);
    Pentagon &operator=(Pentagon &&other) noexcept;
};

#endif