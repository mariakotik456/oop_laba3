#include "Rhombus.h"
#include <iostream>
#include <cmath>
#include <stdexcept>

Rhombus::Rhombus(const std::vector<Point> &vertices)
{
    if (vertices.size() != 4)
    {
        throw std::invalid_argument("Rhombus must have exactly 4 vertices");
    }
    this->vertices = vertices;
}

Rhombus::Rhombus(double diagonal1, double diagonal2)
{
    if (diagonal1 <= 0 || diagonal2 <= 0)
    {
        throw std::invalid_argument("Diagonals must be positive");
    }
    calculateVerticesFromDiagonals(diagonal1, diagonal2);
}

void Rhombus::calculateVerticesFromDiagonals(double d1, double d2)
{
    vertices.clear();
    // Создаем ромб с центром в (0,0) и диагоналями по осям
    vertices.emplace_back(0, d2 / 2);  // Верхняя вершина
    vertices.emplace_back(d1 / 2, 0);  // Правая вершина
    vertices.emplace_back(0, -d2 / 2); // Нижняя вершина
    vertices.emplace_back(-d1 / 2, 0); // Левая вершина
}

Point Rhombus::center() const
{
    double sum_x = 0, sum_y = 0;
    for (const auto &vertex : vertices)
    {
        sum_x += vertex.x;
        sum_y += vertex.y;
    }
    return Point(sum_x / 4, sum_y / 4);
}

double Rhombus::area() const
{
    // Для ромба можно использовать формулу через диагонали
    // Находим длины диагоналей
    double d1 = std::sqrt(std::pow(vertices[0].x - vertices[2].x, 2) +
                          std::pow(vertices[0].y - vertices[2].y, 2));
    double d2 = std::sqrt(std::pow(vertices[1].x - vertices[3].x, 2) +
                          std::pow(vertices[1].y - vertices[3].y, 2));
    return (d1 * d2) / 2.0;
}

void Rhombus::print(std::ostream &os) const
{
    os << "Rhombus vertices: ";
    for (const auto &vertex : vertices)
    {
        os << "(" << vertex.x << ", " << vertex.y << ") ";
    }
}

void Rhombus::read(std::istream &is)
{
    vertices.clear();
    std::cout << "Choose input method for Rhombus:" << std::endl;
    std::cout << "1. Enter 4 vertices" << std::endl;
    std::cout << "2. Enter two diagonals" << std::endl;
    std::cout << "Choice: ";

    int choice;
    is >> choice;

    if (choice == 1)
    {
        std::cout << "Enter 4 vertices for Rhombus (x y for each):" << std::endl;
        for (int i = 0; i < 4; i++)
        {
            double x, y;
            is >> x >> y;
            vertices.emplace_back(x, y);
        }
    }
    else if (choice == 2)
    {
        std::cout << "Enter two diagonals (d1 d2): ";
        double d1, d2;
        is >> d1 >> d2;
        calculateVerticesFromDiagonals(d1, d2);
    }
    else
    {
        throw std::invalid_argument("Invalid choice");
    }
}

bool Rhombus::operator==(const Figure &other) const
{
    const Rhombus *otherRhombus = dynamic_cast<const Rhombus *>(&other);
    if (!otherRhombus)
        return false;

    if (vertices.size() != otherRhombus->vertices.size())
        return false;

    for (size_t i = 0; i < vertices.size(); i++)
    {
        if (!(vertices[i] == otherRhombus->vertices[i]))
        {
            return false;
        }
    }
    return true;
}

Rhombus::Rhombus(const Rhombus &other)
{
    vertices = other.vertices;
}

Rhombus::Rhombus(Rhombus &&other) noexcept
{
    vertices = std::move(other.vertices);
}

Rhombus &Rhombus::operator=(const Rhombus &other)
{
    if (this != &other)
    {
        vertices = other.vertices;
    }
    return *this;
}

Rhombus &Rhombus::operator=(Rhombus &&other) noexcept
{
    if (this != &other)
    {
        vertices = std::move(other.vertices);
    }
    return *this;
}