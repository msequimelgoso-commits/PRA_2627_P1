#include <cmath>
#include <iostream>
#include <stdexcept>
#include "Square.h"

Square::Square() : Rectangle() {
    Point2D vertices[N_VERTICES] = {
        Point2D(-1, 1),
        Point2D(1, 1),
        Point2D(1, -1),
        Point2D(-1, -1)
    };
    set_vertices(vertices);
}

Square::Square(std::string color, Point2D* vertices) : Rectangle(color, vertices) {
    // Rectangle acepta cualquier rectángulo; aquí se comprueba que sea un cuadrado.
    set_vertices(vertices);
}

void Square::set_vertices(Point2D* vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("Provided vertices do not build a valid square!");
    }
    Rectangle::set_vertices(vertices);
}

void Square::print() {
    std::cout << *this << std::endl;
}

std::ostream& operator<<(std::ostream &out, const Square &s) {
    out << "[Square: color = " << s.color
        << "; v0 = " << s.vs[0]
        << "; v1 = " << s.vs[1]
        << "; v2 = " << s.vs[2]
        << "; v3 = " << s.vs[3] << "]";
    return out;
}

bool Square::check(Point2D* vertices) {
    if (vertices == nullptr) {
        return false;
    }
    double d01 = Point2D::distance(vertices[0], vertices[1]);
    double d12 = Point2D::distance(vertices[1], vertices[2]);
    double d23 = Point2D::distance(vertices[2], vertices[3]);
    double d30 = Point2D::distance(vertices[3], vertices[0]);
    double eps = 1e-9;
    return std::fabs(d01 - d12) < eps
        && std::fabs(d12 - d23) < eps
        && std::fabs(d23 - d30) < eps;
}
