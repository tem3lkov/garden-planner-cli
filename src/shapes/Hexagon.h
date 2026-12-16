#pragma once

#include "Shape.h"

class Hexagon : public Shape
{
public:
    explicit Hexagon(double side);

    std::string name() const override { return "hexagon"; }
    double area() const override;

    double boxWidth() const override;
    double boxHeight() const override;
    Point centerInBox() const override;
    std::string toSvg(Point center) const override;

private:
    double side;
};