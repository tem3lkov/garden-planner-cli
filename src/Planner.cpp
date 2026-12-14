#include "Planner.h"

#include <cmath>
#include <stdexcept>
#include <string>

constexpr double EPS = 1e-9;

PlantingPlan Planner::plan(const Garden &garden, const Shape &shape)
{
    PlantingPlan result;
    result.centers = gridLayout(garden, shape);

    const double covered = static_cast<double>(result.centers.size()) * shape.area();
    result.coveragePercent = covered / garden.area() * 100.0;
    return result;
}

std::size_t Planner::fitCount(double length, double item, double pitch)
{
    if (item > length + EPS)
        return 0;

    const double count = std::floor((length - item) / pitch + EPS) + 1.0;
    checkLimit(count);
    return static_cast<std::size_t>(count);
}

std::vector<double> Planner::positions(double length, double item, double pitch)
{
    const std::size_t count = fitCount(length, item, pitch);
    std::vector<double> result;
    result.reserve(count);

    for (std::size_t i = 0; i < count; i++)
        result.push_back(static_cast<double>(i) * pitch);

    return result;
}

void Planner::checkLimit(double count)
{
    if (count > static_cast<double>(Planner::MAX_PLANTS))
        throw std::length_error("Too many plants(limit is " + 
                                std::to_string(Planner::MAX_PLANTS) +
                                "). Use a bigger plant or a smaller garden.");
}

// Standard arrangement for all shapes.
std::vector<Point> Planner::gridLayout(const Garden &garden, const Shape &shape)
{
    const double w = shape.boxWidth();
    const double h = shape.boxHeight();

    const std::vector<double> xs = positions(garden.getWidth(), w, w);
    const std::vector<double> ys = positions(garden.getHeight(), h, h);
    checkLimit(static_cast<double>(xs.size()) * static_cast<double>(ys.size()));

    const Point offset = shape.centerInBox();

    std::vector<Point> centers;
    centers.reserve(xs.size() * ys.size());
    for (double y : ys)
        for (double x : xs)
            centers.push_back({x + offset.x, y + offset.y});

    return centers;
}
