#pragma once

#include "Garden.h"
#include "Planner.h"
#include "Shape.h"

#include <cmath>
#include <fstream>
#include <sstream>
#include <string>

// Small tolerance for rounding errors with decimals
const double EPS = 1e-7;

// Rule: no plant sticks out of the garden.
inline bool allInside(const Garden &garden, const Shape &shape, const PlantingPlan &plan)
{
    const Point offset = shape.centerInBox();

    for (const Point &center : plan.centers)
    {
        // Bottom-left corner of this plant's box.
        const double left = center.x - offset.x;
        const double bottom = center.y - offset.y;

        const bool outLeft = left < -EPS;
        const bool outBottom = bottom < -EPS;
        const bool outRight = left + shape.boxWidth() > garden.getWidth() + EPS;
        const bool outTop = bottom + shape.boxHeight() > garden.getHeight() + EPS;

        if (outLeft || outBottom || outRight || outTop)
            return false;
    }
    return true;
}

// Rule: the boxes of two plants never overlap.
// Two boxes overlap only if they are too close both horizontally and vertically.
inline bool noBoxOverlap(const Shape &shape, const PlantingPlan &plan)
{
    for (std::size_t i = 0; i < plan.centers.size(); i++)
        for (std::size_t j = i + 1; j < plan.centers.size(); j++)
        {
            const double dx = std::fabs(plan.centers[i].x - plan.centers[j].x);
            const double dy = std::fabs(plan.centers[i].y - plan.centers[j].y);

            if (dx < shape.boxWidth() - EPS && dy < shape.boxHeight() - EPS)
                return false;
        }
    return true;
}

// Rule: two circles never overlap (their centers are at least d apart).
inline bool noCircleOverlap(double diameter, const PlantingPlan &plan)
{
    for (std::size_t i = 0; i < plan.centers.size(); i++)
        for (std::size_t j = i + 1; j < plan.centers.size(); j++)
        {
            const double dx = plan.centers[i].x - plan.centers[j].x;
            const double dy = plan.centers[i].y - plan.centers[j].y;
            const double distance = std::sqrt(dx * dx + dy * dy);

            if (distance < diameter - EPS)
                return false;
        }
    return true;
}

// Reads a whole file back into a string, to check what was written.
inline std::string readFile(const std::string &path)
{
    std::ifstream file(path);
    std::stringstream content;
    content << file.rdbuf();
    return content.str();
}

// Counts how many times 'part' appears in 'text'.
inline std::size_t countOf(const std::string &text, const std::string &part)
{
    std::size_t count = 0;
    for (std::size_t pos = text.find(part); pos != std::string::npos; pos = text.find(part, pos + 1))
        count++;
    return count;
}
