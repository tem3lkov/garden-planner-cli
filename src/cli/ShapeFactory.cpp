#include "ShapeFactory.h"
#include "InputParser.h"

#include "Circle.h"
#include "Hexagon.h"
#include "Triangle.h"

#include <stdexcept>

std::unique_ptr<Shape> makeShape(const std::string &kind, double size)
{
    if (kind == "circle")
        return std::make_unique<Circle>(size);
    if (kind == "hexagon")
        return std::make_unique<Hexagon>(size);
    if (kind == "triangle")
        return std::make_unique<Triangle>(size);

    throw std::invalid_argument("Unknown plant shape '" + shorten(kind) +
                                "'. Use circle, hexagon or triangle.");
}
