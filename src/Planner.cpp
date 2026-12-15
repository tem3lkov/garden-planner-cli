#include "Planner.h"

#include <cmath>
#include <stdexcept>
#include <string>

// Small tolerance for rounding, so 380 / 76 gives 5 and not 4.999...
constexpr double EPS = 1e-9;

PlantingPlan Planner::plan(const Garden &garden, const Shape &shape, bool staggered)
{
    if (staggered && !shape.supportsStaggeredRows())
        throw std::invalid_argument("The alternative arrangement is only allowed for circles.");

    PlantingPlan result;
    result.centers = staggered ? staggeredLayout(garden, shape.boxWidth())
                               : gridLayout(garden, shape);

    const double covered = static_cast<double>(result.centers.size()) * shape.area();
    result.coveragePercent = covered / garden.area() * 100.0;
    return result;
}

std::size_t Planner::fitCount(double length, double item, double pitch)
{
    if (item > length + EPS)
        return 0;

    // The first item takes its full size, every next one adds one pitch.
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
    if (count > static_cast<double>(MAX_PLANTS))
        throw std::length_error("Too many plants (limit is " + std::to_string(MAX_PLANTS) +
                                "). Use a bigger plant or a smaller garden.");
}

// Grid of boxes - the same code works for all three shapes.
std::vector<Point> Planner::gridLayout(const Garden &garden, const Shape &shape)
{
    const double w = shape.boxWidth();
    const double h = shape.boxHeight();

    const std::vector<double> columnLefts = positions(garden.getWidth(), w, w);
    const std::vector<double> rowBottoms = positions(garden.getHeight(), h, h);
    checkLimit(static_cast<double>(columnLefts.size()) * static_cast<double>(rowBottoms.size()));

    const Point offset = shape.centerInBox();

    std::vector<Point> centers;
    centers.reserve(columnLefts.size() * rowBottoms.size());
    for (double y : rowBottoms)
        for (double x : columnLefts)
            centers.push_back({x + offset.x, y + offset.y});

    return centers;
}

// Alternative arrangement for circles, every odd row is moved
// right by r, so its circles drop into the gaps of the row below.
std::vector<Point> Planner::staggeredLayout(const Garden &garden, double d)
{
    const double r = d / 2.0;
    const double rowStep = d * std::sqrt(3.0) / 2.0; // rows sink into each other, so less than d

    const std::vector<double> rowBottoms = positions(garden.getHeight(), d, rowStep);

    // The odd row starts r later, so it may fit one circle less.
    const std::size_t evenRowCount = fitCount(garden.getWidth(), d, d);
    const std::size_t oddRowCount = fitCount(garden.getWidth() - r, d, d);
    checkLimit(static_cast<double>(rowBottoms.size()) * static_cast<double>(evenRowCount));

    std::vector<Point> centers;
    centers.reserve(rowBottoms.size() * evenRowCount);

    for (std::size_t row = 0; row < rowBottoms.size(); row++)
    {
        const bool isOddRow = (row % 2 == 1);
        const std::size_t count = isOddRow ? oddRowCount : evenRowCount;
        const double firstCenterX = isOddRow ? d : r; // r + r = d for an odd row
        const double centerY = rowBottoms[row] + r;

        for (std::size_t col = 0; col < count; col++)
        {
            const double centerX = firstCenterX + static_cast<double>(col) * d;
            centers.push_back({centerX, centerY});
        }
    }

    return centers;
}