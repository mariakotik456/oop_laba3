#ifndef RHOMBUS_H
#define RHOMBUS_H

#include "Figure.h"

class Rhombus : public Figure
{
public:
    Rhombus() = default;
    Rhombus(const std::vector<Point> &vertices);
    Rhombus(double diagonal1, double diagonal2);

    Point center() const override;
    double area() const override;
    void print(std::ostream &os) const override;
    void read(std::istream &is) override;
    bool operator==(const Figure &other) const override;

    Rhombus(const Rhombus &other);
    Rhombus(Rhombus &&other) noexcept;
    Rhombus &operator=(const Rhombus &other);
    Rhombus &operator=(Rhombus &&other) noexcept;

private:
    void calculateVerticesFromDiagonals(double d1, double d2);
};

#endif