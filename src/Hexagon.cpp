#include "Hexagon.h"
#include "Validation.h"

#include <cmath>

Hexagon::Hexagon(double side)
    : side(requireSize(side, "Hexagon side"))
{
}

// Area = 6 * (a^2 * sqrt(3) / 4) = 3 * sqrt(3) / 2 * a^2.
// Why: the hexagon is 6 equilateral triangles with side a.
double Hexagon::area() const
{
    return 3.0 * std::sqrt(3.0) / 2.0 * this->side * this->side;
}

// Width = 2 * a.
// Why: left vertex to right vertex = 2 sides.
double Hexagon::boxWidth() const
{
    return this->side * 2.0;
}

// Height = 2 * (a * sqrt(3) / 2) = a * sqrt(3).
// Why: top side to bottom side = 2 triangle heights.
double Hexagon::boxHeight() const
{
    return std::sqrt(3.0) * this->side;
}

// Centre = (width / 2, height / 2).
// Why: the hexagon is symmetric.
Point Hexagon::centerInBox() const
{
    return {boxWidth() / 2.0, boxHeight() / 2.0};
}
