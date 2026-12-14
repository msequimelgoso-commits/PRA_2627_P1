#include <iostream>
#include <stdexcept>
#include "Square.h"

int main() {
    Square r1;
    std::cout << "r1 = " << r1 << std::endl;
    std::cout << "r1.area() => " << r1.area() << "; r1.perimeter() => " << r1.perimeter()
              << std::endl;
    std::cout << std::endl;

    Point2D vs[4] = {
        Point2D(-2, 2),
        Point2D(2, 2),
        Point2D(2, -2),
        Point2D(-2, -2)
    };
    Square r2("green", vs);
    std::cout << "r2 = " << r2 << std::endl;
    std::cout << "r2.area() => " << r2.area() << "; r2.perimeter() => " << r2.perimeter()
              << std::endl;
    std::cout << std::endl;

    Point2D bad[4] = {
        Point2D(0, 0),
        Point2D(1, 0),
        Point2D(1, 3),
        Point2D(0, 3)
    };
    try {
        r2.set_vertices(bad);
        std::cout << "r2.set_vertices(...) => no exception!" << std::endl;
    } catch (const std::invalid_argument &e) {
        std::cout << "r2.set_vertices(...) => std::invalid_argument: " << e.what() << std::endl;
    }

    return 0;
}
