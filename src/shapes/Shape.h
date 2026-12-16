#pragma once

#include "Point.h"

#include <string>

class Shape
{
public:
    virtual ~Shape() = default;

    virtual std::string name() const = 0;
    virtual std::string sizeName() const = 0; // "diameter" or "side"
    virtual double size() const = 0;
    virtual double area() const = 0;

    virtual double boxWidth() const = 0;
    virtual double boxHeight() const = 0;

    // Geometric center relative to the bottom-left corner of the box
    virtual Point centerInBox() const = 0;

    virtual bool supportsStaggeredRows() const { return false; }
    virtual std::string toSvg(Point center) const = 0;
};
