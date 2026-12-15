#include "Circle.h"
#include "Validation.h"

const double PI = 3.14159265358979323846;

Circle::Circle(double diameter)
    : diameter(requireSize(diameter, "Circle diameter"))
{
}

// Area = pi * r^2, where r = d / 2.
double Circle::area() const
{
    const double r = this->diameter / 2.0;
    return PI * r * r;
}

// Centre = (r, r).
// Why: the box is d x d and the circle is symmetric.
Point Circle::centerInBox() const
{
    const double r = this->diameter / 2.0;
    return {r, r};
}
