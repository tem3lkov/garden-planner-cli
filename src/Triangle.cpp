#include "Triangle.h"
#include "Validation.h"

#include <cmath>

Triangle::Triangle(double side)
    : side(requireSize(side, "Triangle side"))
{
}

// Area = base * height / 2.
double Triangle::area() const
{
    return this->side * boxHeight() / 2.0;
}

// Height = sqrt(a^2 - (a / 2)^2) = a * sqrt(3) / 2.
// Why: Pythagoras on one half of the triangle.
double Triangle::boxHeight() const
{
    return std::sqrt(3.0) / 2.0 * this->side;
}

// Centre = (a / 2, h / 3).
// Why: the medians cross at h / 3 above the base, not in the middle.
Point Triangle::centerInBox() const
{
    return {this->side / 2.0, boxHeight() / 3.0};
}
