#pragma once

#include "Shape.h"

class Triangle : public Shape
{
public:
    explicit Triangle(double side);

    std::string name() const override { return "triangle"; }
    std::string sizeName() const override { return "side"; }
    double size() const override { return this->side; }
    double area() const override;

    double boxWidth() const override { return this->side; }
    double boxHeight() const override;
    Point centerInBox() const override;
    std::string toSvg(Point center) const override;

private:
    double side;
};
