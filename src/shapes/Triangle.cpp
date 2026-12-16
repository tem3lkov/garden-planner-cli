#include "Triangle.h"
#include "Validation.h"

#include <cmath>
#include <sstream>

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

// Center = (a / 2, h / 3).
// Why: the medians cross at h / 3 above the base, not in the middle.
Point Triangle::centerInBox() const
{
    return {this->side / 2.0, boxHeight() / 3.0};
}

std::string Triangle::toSvg(Point c) const
{
    const double h = boxHeight();
    const double baseY = c.y - h / 3.0;

    std::ostringstream out;
    out.precision(10); // the default 6 digits round big coordinates
    out << "<polygon points=\""
        << c.x - this->side / 2 << ',' << baseY << ' '
        << c.x + this->side / 2 << ',' << baseY << ' '
        << c.x << ',' << baseY + h << "\"/>";
    return out.str();
}
