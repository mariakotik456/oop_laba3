#include <gtest/gtest.h>
#include "Pentagon.h"
#include "Hexagon.h"
#include "Rhombus.h"
#include "Array.h"
#include <sstream>
#include <memory>

TEST(PointTest, EqualityOperator)
{
    Point p1(1.0, 2.0);
    Point p2(1.0, 2.0);
    Point p3(1.1, 2.0);

    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

TEST(PentagonTest, InvalidConstructor)
{
    std::vector<Point> vertices = {{0, 0}, {1, 0}}; // Only 2 vertices

    EXPECT_THROW(Pentagon pentagon(vertices), std::invalid_argument);
}

TEST(PentagonTest, CopyAndMove)
{
    std::vector<Point> vertices = {
        {0, 0}, {1, 0}, {1.5, 0.8}, {0.5, 1.3}, {-0.5, 0.8}};

    Pentagon pentagon1(vertices);
    Pentagon pentagon2 = pentagon1;            // Copy
    Pentagon pentagon3 = std::move(pentagon1); // Move

    EXPECT_TRUE(pentagon2 == pentagon3);
}

TEST(PentagonTest, InputOutput)
{
    Pentagon pentagon;
    std::stringstream ss;
    ss << "0 0 1 0 1.5 0.8 0.5 1.3 -0.5 0.8";

    EXPECT_NO_THROW(ss >> pentagon);
    EXPECT_GT(pentagon.area(), 0);
}

TEST(HexagonTest, ConstructorAndArea)
{
    std::vector<Point> vertices = {
        {0, 1}, {0.866, 0.5}, {0.866, -0.5}, {0, -1}, {-0.866, -0.5}, {-0.866, 0.5}};

    Hexagon hexagon(vertices);

    EXPECT_NEAR(hexagon.center().x, 0, 1e-9);
    EXPECT_NEAR(hexagon.center().y, 0, 1e-9);
    EXPECT_GT(hexagon.area(), 0);
}

TEST(HexagonTest, Comparison)
{
    std::vector<Point> vertices1 = {
        {0, 1}, {0.866, 0.5}, {0.866, -0.5}, {0, -1}, {-0.866, -0.5}, {-0.866, 0.5}};

    std::vector<Point> vertices2 = {
        {0, 1}, {0.866, 0.5}, {0.866, -0.5}, {0, -1}, {-0.866, -0.5}, {-0.866, 0.5}};

    Hexagon hexagon1(vertices1);
    Hexagon hexagon2(vertices2);

    EXPECT_TRUE(hexagon1 == hexagon2);
}

TEST(RhombusTest, ConstructorFromDiagonals)
{
    Rhombus rhombus(4.0, 6.0);

    EXPECT_NEAR(rhombus.area(), 12.0, 1e-9);
    EXPECT_NEAR(rhombus.center().x, 0, 1e-9);
    EXPECT_NEAR(rhombus.center().y, 0, 1e-9);
}

TEST(RhombusTest, ConstructorFromVertices)
{
    std::vector<Point> vertices = {
        {0, 3}, {2, 0}, {0, -3}, {-2, 0}};

    Rhombus rhombus(vertices);

    EXPECT_NEAR(rhombus.area(), 12.0, 1e-9);
    EXPECT_NEAR(rhombus.center().x, 0, 1e-9);
    EXPECT_NEAR(rhombus.center().y, 0, 1e-9);
}

TEST(RhombusTest, InvalidDiagonals)
{
    EXPECT_THROW(Rhombus rhombus(-1.0, 2.0), std::invalid_argument);
    EXPECT_THROW(Rhombus rhombus(0.0, 2.0), std::invalid_argument);
}

TEST(ArrayTest, AddAndRemove)
{
    Array array;

    auto pentagon = std::make_shared<Pentagon>();
    std::vector<Point> vertices = {
        {0, 0}, {1, 0}, {1.5, 0.8}, {0.5, 1.3}, {-0.5, 0.8}};
    *pentagon = Pentagon(vertices);

    array.addFigure(pentagon);
    EXPECT_EQ(array.size(), 1);

    array.removeFigure(0);
    EXPECT_EQ(array.size(), 0);
}

TEST(ArrayTest, TotalArea)
{
    Array array;

    auto rhombus = std::make_shared<Rhombus>(4.0, 6.0);
    array.addFigure(rhombus);

    auto rhombus2 = std::make_shared<Rhombus>(3.0, 4.0);
    array.addFigure(rhombus2);

    EXPECT_NEAR(array.totalArea(), 18.0, 1e-9);
}

TEST(ArrayTest, RemoveInvalidIndex)
{
    Array array;

    EXPECT_THROW(array.removeFigure(0), std::out_of_range);
    EXPECT_THROW(array.removeFigure(-1), std::out_of_range);

    auto rhombus = std::make_shared<Rhombus>(4.0, 6.0);
    array.addFigure(rhombus);

    EXPECT_THROW(array.removeFigure(1), std::out_of_range);
}

TEST(ArrayTest, Clear)
{
    Array array;

    auto rhombus = std::make_shared<Rhombus>(4.0, 6.0);
    array.addFigure(rhombus);
    array.addFigure(rhombus);

    EXPECT_EQ(array.size(), 2);
    array.clear();
    EXPECT_EQ(array.size(), 0);
}

TEST(PolymorphismTest, FigurePointer)
{
    std::shared_ptr<Figure> figure1 = std::make_shared<Pentagon>();
    std::shared_ptr<Figure> figure2 = std::make_shared<Hexagon>();
    std::shared_ptr<Figure> figure3 = std::make_shared<Rhombus>(4.0, 6.0);

    Array array;
    array.addFigure(figure1);
    array.addFigure(figure2);
    array.addFigure(figure3);

    EXPECT_EQ(array.size(), 3);
    EXPECT_GT(array.totalArea(), 0);
}

TEST(ConversionTest, DoubleConversion)
{
    Rhombus rhombus(4.0, 6.0);
    double area = static_cast<double>(rhombus);

    EXPECT_NEAR(area, 12.0, 1e-9);
}

TEST(IOTest, OutputOperator)
{
    Rhombus rhombus(4.0, 6.0);
    std::stringstream ss;

    EXPECT_NO_THROW(ss << rhombus);
    EXPECT_FALSE(ss.str().empty());
}