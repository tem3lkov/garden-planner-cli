#include "Circle.h"
#include "Garden.h"
#include "Planner.h"

#include <iostream>

int main()
{
    Garden garden(380, 250);
    Circle circle(76);
    PlantingPlan plan = Planner::plan(garden, circle);

    std::cout << "Plants: " << plan.centers.size() << std::endl;
    std::cout << "Coverage: " << plan.coveragePercent << "%" << std::endl;

    for (const Point& c : plan.centers)
        std::cout << "(" << c.x << ", " << c.y << ")" << std::endl;

    return 0;
}