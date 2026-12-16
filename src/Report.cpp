#include "Report.h"

#include <iomanip>
#include <ostream>

void printText(std::ostream &out, const Garden &garden, const Shape &shape,
               bool staggered, bool distribute, const PlantingPlan &plan)
{
    out << std::fixed << std::setprecision(2);
    out << "Garden: " << garden.getWidth() << " x " << garden.getHeight() << " cm\n"
        << "Plant: " << shape.name()
        << " | alternative: " << (staggered ? "on" : "off")
        << " | distribute: " << (distribute ? "on" : "off") << '\n'
        << "Number of plants: " << plan.centers.size() << '\n'
        << "Covered area: " << plan.coveragePercent << " %\n"
        << "Centers (x, y):\n";

    for (std::size_t i = 0; i < plan.centers.size(); i++)
        out << "  " << i + 1 << ": (" << plan.centers[i].x << ", " << plan.centers[i].y << ")\n";
}