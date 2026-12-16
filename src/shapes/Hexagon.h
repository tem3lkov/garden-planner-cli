#pragma once

#include "Shape.h"

class Hexagon : public Shape
{
public:
    explicit Hexagon(double side);

    std::string name() const override { return "hexagon"; }
    std::string sizeName() const override { return "side"; }
    double size() const override { return this->side; }
    double area() const override;

    double boxWidth() const override;
    double boxHeight() const override;
    Point centerInBox() const override;
    std::string toSvg(Point center) const override;

private:
    double side;
};
