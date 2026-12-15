#pragma once

#include "Garden.h"
#include "Point.h"
#include "Shape.h"

#include <vector>

struct PlantingPlan
{
    std::vector<Point> centers;
    double coveragePercent = 0.0;
};

class Planner
{
public:
    // Upper limit so a tiny plant in a huge garden cannot exhaust the memory.
    static constexpr std::size_t MAX_PLANTS = 1000000;

    static PlantingPlan plan(const Garden &garden, const Shape &shape,
                             bool staggered = false);

    // How many items of size item, placed every pitch, fit in length.
    static std::size_t fitCount(double length, double item, double pitch);

    // Start coordinates left-bottom edge of the items.
    static std::vector<double> positions(double length, double item, double pitch);

private:
    static void checkLimit(double count);
    static std::vector<Point> gridLayout(const Garden &garden, const Shape &shape);
    static std::vector<Point> staggeredLayout(const Garden& garden, double diameter);
};
