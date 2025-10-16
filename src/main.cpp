#include <iostream>
#include <memory>
#include <limits>
#include "Pentagon.h"
#include "Hexagon.h"
#include "Rhombus.h"
#include "Array.h"

void displayMenu()
{
    std::cout << "\n=== Figure Management System ===" << std::endl;
    std::cout << "1. Add Pentagon" << std::endl;
    std::cout << "2. Add Hexagon" << std::endl;
    std::cout << "3. Add Rhombus" << std::endl;
    std::cout << "4. Remove Figure by Index" << std::endl;
    std::cout << "5. Print All Figures" << std::endl;
    std::cout << "6. Calculate Total Area" << std::endl;
    std::cout << "7. Clear All Figures" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "Choose an option: ";
}

int main()
{
    Array figureArray;
    int choice;

    do
    {
        displayMenu();
        std::cin >> choice;

        switch (choice)
        {
        case 1:
        {
            auto pentagon = std::make_shared<Pentagon>();
            try
            {
                std::cin >> *pentagon;
                figureArray.addFigure(pentagon);
                std::cout << "Pentagon added successfully!" << std::endl;
            }
            catch (const std::exception &e)
            {
                std::cout << "Error: " << e.what() << std::endl;
            }
            break;
        }

        case 2:
        {
            auto hexagon = std::make_shared<Hexagon>();
            try
            {
                std::cin >> *hexagon;
                figureArray.addFigure(hexagon);
                std::cout << "Hexagon added successfully!" << std::endl;
            }
            catch (const std::exception &e)
            {
                std::cout << "Error: " << e.what() << std::endl;
            }
            break;
        }

        case 3:
        {
            auto rhombus = std::make_shared<Rhombus>();
            try
            {
                std::cin >> *rhombus;
                figureArray.addFigure(rhombus);
                std::cout << "Rhombus added successfully!" << std::endl;
            }
            catch (const std::exception &e)
            {
                std::cout << "Error: " << e.what() << std::endl;
            }
            break;
        }

        case 4:
        {
            if (figureArray.size() == 0)
            {
                std::cout << "Array is empty!" << std::endl;
                break;
            }

            std::cout << "Enter index to remove (0-" << figureArray.size() - 1 << "): ";
            int index;
            std::cin >> index;

            try
            {
                figureArray.removeFigure(index);
                std::cout << "Figure removed successfully!" << std::endl;
            }
            catch (const std::exception &e)
            {
                std::cout << "Error: " << e.what() << std::endl;
            }
            break;
        }

        case 5:
        {
            if (figureArray.size() == 0)
            {
                std::cout << "Array is empty!" << std::endl;
            }
            else
            {
                figureArray.printAll();
            }
            break;
        }

        case 6:
        {
            double total = figureArray.totalArea();
            std::cout << "Total area of all figures: " << total << std::endl;
            break;
        }

        case 7:
        {
            figureArray.clear();
            std::cout << "All figures cleared!" << std::endl;
            break;
        }

        case 0:
            std::cout << "Goodbye!" << std::endl;
            break;

        default:
            std::cout << "Invalid option! Please try again." << std::endl;
            break;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    } while (choice != 0);

    return 0;
}