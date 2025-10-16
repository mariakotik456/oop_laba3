#include "Pentagon.h"
#include <iostream>
#include <cmath>
#include <stdexcept>

Pentagon::Pentagon(const std::vector<Point> &vertices)
{
    if (vertices.size() != 5)
    {
        throw std::invalid_argument("Pentagon must have exactly 5 vertices");
    }
    this->vertices = vertices;
}

Point Pentagon::center() const
{
    double sum_x = 0, sum_y = 0;
    for (const auto &vertex : vertices)
    {
        sum_x += vertex.x;
        sum_y += vertex.y;
    }
    return Point(sum_x / 5, sum_y / 5);
}

double Pentagon::area() const
{
    // Shoelace formula for polygon area
    double area = 0;
    int n = vertices.size();
    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        area += vertices[i].x * vertices[j].y - vertices[j].x * vertices[i].y;
    }
    return std::abs(area) / 2.0;
}

void Pentagon::print(std::ostream &os) const
{
    os << "Pentagon vertices: ";
    for (const auto &vertex : vertices)
    {
        os << "(" << vertex.x << ", " << vertex.y << ") ";
    }
}

void Pentagon::read(std::istream &is)
{
    vertices.clear();
    std::cout << "Enter 5 vertices for Pentagon (x y for each):" << std::endl;
    for (int i = 0; i < 5; i++)
    {
        double x, y;
        is >> x >> y;
        vertices.emplace_back(x, y);
    }
}

bool Pentagon::operator==(const Figure &other) const
{
    const Pentagon *otherPentagon = dynamic_cast<const Pentagon *>(&other);
    if (!otherPentagon)
        return false;

    if (vertices.size() != otherPentagon->vertices.size())
        return false;

    for (size_t i = 0; i < vertices.size(); i++)
    {
        if (!(vertices[i] == otherPentagon->vertices[i]))
        {
            return false;
        }
    }
    return true;
}

Pentagon::Pentagon(const Pentagon &other)
{
    vertices = other.vertices;
}

Pentagon::Pentagon(Pentagon &&other) noexcept
{
    vertices = std::move(other.vertices);
}

Pentagon &Pentagon::operator=(const Pentagon &other)
{
    if (this != &other)
    {
        vertices = other.vertices;
    }
    return *this;
}

Pentagon &Pentagon::operator=(Pentagon &&other) noexcept
{
    if (this != &other)
    {
        vertices = std::move(other.vertices);
    }
    return *this;
}