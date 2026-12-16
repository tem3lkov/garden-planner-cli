#pragma once

// Rectangle garden with bottom-left corner (0, 0)
class Garden
{
public:
    Garden(double width, double height);

    double getWidth() const { return this->width; }
    double getHeight() const { return this->height; }
    double area() const { return this->width * this->height; }

private:
    double width;
    double height;
};
