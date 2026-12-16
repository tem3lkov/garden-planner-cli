#pragma once

#include "Shape.h"

class Circle : public Shape
{
public:
    explicit Circle(double diameter);

    std::string name() const override { return "circle"; }
    std::string sizeName() const override { return "diameter"; }
    double size() const override { return this->diameter; }
    double area() const override;

    double boxWidth() const override { return this->diameter; }
    double boxHeight() const override { return this->diameter; }
    Point centerInBox() const override;

    bool supportsStaggeredRows() const override { return true; }
    std::string toSvg(Point center) const override;

private:
    double diameter;
};
