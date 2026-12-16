#include "Planner.h"

#include <cmath>
#include <stdexcept>
#include <string>

// Small tolerance for rounding, so 0.3 / 0.1 gives 3 and not 2.999...
constexpr double EPS = 1e-9;

PlantingPlan Planner::plan(const Garden &garden, const Shape &shape, bool staggered, bool distribute)
{
    if (staggered && !shape.supportsStaggeredRows())
        throw std::invalid_argument("The alternative arrangement is only allowed for circles.");

    PlantingPlan result;
    result.centers = staggered ? staggeredLayout(garden, shape.boxWidth(), distribute)
                               : gridLayout(garden, shape, distribute);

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

std::vector<double> Planner::positions(double length, double item, double pitch, bool distribute)
{
    const std::size_t count = fitCount(length, item, pitch);
    std::vector<double> result;
    result.reserve(count);

    if (count == 0)
        return result;

    if (distribute && count == 1)
    {
        // A single item cannot touch both borders - put it in the middle.
        result.push_back((length - item) / 2.0);
        return result;
    }

    // Spread the free space evenly: the first item touches the start,
    // the last one touches the end. The new step is never smaller than the old one.
    const double step = distribute ? (length - item) / static_cast<double>(count - 1) : pitch;

    for (std::size_t i = 0; i < count; i++)
        result.push_back(static_cast<double>(i) * step);

    return result;
}

void Planner::checkLimit(double count)
{
    if (count > static_cast<double>(MAX_PLANTS))
        throw std::length_error("Too many plants (limit is " + std::to_string(MAX_PLANTS) +
                                "). Use a bigger plant or a smaller garden.");
}

// Grid of boxes - the same code works for all three shapes.
std::vector<Point> Planner::gridLayout(const Garden &garden, const Shape &shape, bool distribute)
{
    const double w = shape.boxWidth();
    const double h = shape.boxHeight();

    const std::vector<double> columnLefts = positions(garden.getWidth(), w, w, distribute);
    const std::vector<double> rowBottoms = positions(garden.getHeight(), h, h, distribute);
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
// With 'distribute' the rows are spread bottom to top, and the circles in a row
// are spread with a bigger step s. The odd rows move by s / 2, so they still sit over the gaps.
std::vector<Point> Planner::staggeredLayout(const Garden &garden, double d, bool distribute)
{
    const double r = d / 2.0;

    // The odd row starts r later, so it may fit one circle less.
    const std::size_t evenRowCount = fitCount(garden.getWidth(), d, d);
    const std::size_t oddRowCount = fitCount(garden.getWidth() - r, d, d);

    // Garden narrower than 1.5 d: a moved row would stay empty, so keep normal rows.
    const bool canShift = oddRowCount > 0;
    const double rowStep = canShift ? d * std::sqrt(3.0) / 2.0 : d; // rows sink into each other, so less than d

    const std::vector<double> rowBottoms = positions(garden.getHeight(), d, rowStep, distribute);
    checkLimit(static_cast<double>(rowBottoms.size()) * static_cast<double>(evenRowCount));

    // Step inside a row: d, or bigger with 'distribute' so the rows reach the right border.
    // When the odd row has one circle less (or there is no odd row), the even row
    // touches both borders. Otherwise the even row touches the left border and the odd row the right one.
    const double freeWidth = garden.getWidth() - d;
    const bool evenRowSpansWidth = oddRowCount < evenRowCount || rowBottoms.size() == 1;
    double step = d;
    double firstCenterX = r;
    if (distribute && canShift && evenRowSpansWidth && evenRowCount > 1)
        step = freeWidth / static_cast<double>(evenRowCount - 1);
    else if (distribute && canShift && !evenRowSpansWidth)
        step = freeWidth / (static_cast<double>(evenRowCount) - 0.5);
    else if (distribute)
        firstCenterX = garden.getWidth() / 2.0; // one circle per row, center it like the grid

    std::vector<Point> centers;
    centers.reserve(rowBottoms.size() * evenRowCount);

    for (std::size_t row = 0; row < rowBottoms.size(); row++)
    {
        const bool isOddRow = canShift && row % 2 == 1;
        const std::size_t count = isOddRow ? oddRowCount : evenRowCount;
        const double rowStartX = isOddRow ? firstCenterX + step / 2.0 : firstCenterX;
        const double centerY = rowBottoms[row] + r;

        for (std::size_t col = 0; col < count; col++)
        {
            const double centerX = rowStartX + static_cast<double>(col) * step;
            centers.push_back({centerX, centerY});
        }
    }

    return centers;
}
