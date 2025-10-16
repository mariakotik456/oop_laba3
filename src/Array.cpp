#include "Array.h"
#include <iostream>
#include <stdexcept>

void Array::addFigure(std::shared_ptr<Figure> figure)
{
    figures.push_back(figure);
}

void Array::removeFigure(int index)
{
    if (index >= 0 && index < static_cast<int>(figures.size()))
    {
        figures.erase(figures.begin() + index);
    }
    else
    {
        throw std::out_of_range("Index out of range");
    }
}

std::shared_ptr<Figure> Array::getFigure(int index) const
{
    if (index >= 0 && index < static_cast<int>(figures.size()))
    {
        return figures[index];
    }
    throw std::out_of_range("Index out of range");
}

size_t Array::size() const
{
    return figures.size();
}

double Array::totalArea() const
{
    double total = 0;
    for (const auto &figure : figures)
    {
        total += figure->area();
    }
    return total;
}

void Array::printAll() const
{
    for (size_t i = 0; i < figures.size(); i++)
    {
        Point center = figures[i]->center();
        double area = figures[i]->area();
        std::cout << "Figure " << i << ": ";
        figures[i]->print(std::cout);
        std::cout << " | Center: (" << center.x << ", " << center.y
                  << ") | Area: " << area << std::endl;
    }
}

void Array::clear()
{
    figures.clear();
}