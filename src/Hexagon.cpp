#include "Hexagon.h"
#include <iostream>
#include <cmath>
#include <stdexcept>

Hexagon::Hexagon(const std::vector<Point> &vertices)
{
    if (vertices.size() != 6)
    {
        throw std::invalid_argument("Hexagon must have exactly 6 vertices");
    }
    this->vertices = vertices;
}

Point Hexagon::center() const
{
    double sum_x = 0, sum_y = 0;
    for (const auto &vertex : vertices)
    {
        sum_x += vertex.x;
        sum_y += vertex.y;
    }
    return Point(sum_x / 6, sum_y / 6);
}

double Hexagon::area() const
{
    double area = 0;
    int n = vertices.size();
    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        area += vertices[i].x * vertices[j].y - vertices[j].x * vertices[i].y;
    }
    return std::abs(area) / 2.0;
}

void Hexagon::print(std::ostream &os) const
{
    os << "Hexagon vertices: ";
    for (const auto &vertex : vertices)
    {
        os << "(" << vertex.x << ", " << vertex.y << ") ";
    }
}

void Hexagon::read(std::istream &is)
{
    vertices.clear();
    std::cout << "Enter 6 vertices for Hexagon (x y for each):" << std::endl;
    for (int i = 0; i < 6; i++)
    {
        double x, y;
        is >> x >> y;
        vertices.emplace_back(x, y);
    }
}

bool Hexagon::operator==(const Figure &other) const
{
    const Hexagon *otherHexagon = dynamic_cast<const Hexagon *>(&other);
    if (!otherHexagon)
        return false;

    if (vertices.size() != otherHexagon->vertices.size())
        return false;

    for (size_t i = 0; i < vertices.size(); i++)
    {
        if (!(vertices[i] == otherHexagon->vertices[i]))
        {
            return false;
        }
    }
    return true;
}

Hexagon::Hexagon(const Hexagon &other)
{
    vertices = other.vertices;
}

Hexagon::Hexagon(Hexagon &&other) noexcept
{
    vertices = std::move(other.vertices);
}

Hexagon &Hexagon::operator=(const Hexagon &other)
{
    if (this != &other)
    {
        vertices = other.vertices;
    }
    return *this;
}

Hexagon &Hexagon::operator=(Hexagon &&other) noexcept
{
    if (this != &other)
    {
        vertices = std::move(other.vertices);
    }
    return *this;
}