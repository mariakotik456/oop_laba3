#ifndef ARRAY_H
#define ARRAY_H

#include "Figure.h"
#include <memory>
#include <vector>

class Array
{
private:
    std::vector<std::shared_ptr<Figure>> figures;

public:
    Array() = default;

    void addFigure(std::shared_ptr<Figure> figure);
    void removeFigure(int index);
    std::shared_ptr<Figure> getFigure(int index) const;
    size_t size() const;
    double totalArea() const;
    void printAll() const;
    void clear();
};

#endif