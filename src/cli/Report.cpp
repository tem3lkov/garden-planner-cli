#include "Report.h"

#include <iomanip>
#include <ostream>

void printText(std::ostream &out, const Garden &garden, const Shape &shape,
               bool staggered, bool distribute, const PlantingPlan &plan)
{
    out << std::fixed << std::setprecision(2);
    out << "Garden: " << garden.getWidth() << " x " << garden.getHeight() << " cm\n"
        << "Plant: " << shape.name() << ", " << shape.sizeName() << ' ' << shape.size() << " cm"
        << " | alternative: " << (staggered ? "on" : "off")
        << " | distribute: " << (distribute ? "on" : "off") << '\n'
        << "Number of plants: " << plan.centers.size() << '\n'
        << "Covered area: " << plan.coveragePercent << " %\n"
        << "Centers (x, y):\n";

    for (std::size_t i = 0; i < plan.centers.size(); i++)
        out << "  " << i + 1 << ": (" << plan.centers[i].x << ", " << plan.centers[i].y << ")\n";
}

void printSvg(std::ostream &out, const Garden &garden, const Shape &shape,
              const PlantingPlan &plan)
{
    const double w = garden.getWidth();
    const double h = garden.getHeight();
    out.precision(10); // the default 6 digits round big coordinates

    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 " << w << ' ' << h
        << "\" width=\"800\">\n"
        // Flip the y axis, so the origin is the bottom-left corner as in the task.
        << "<g transform=\"translate(0," << h << ") scale(1,-1)\">\n"
        << "<rect x=\"0\" y=\"0\" width=\"" << w << "\" height=\"" << h
        << "\" fill=\"#3cb043\"/>\n"
        << "<g fill=\"#2e6b30\" stroke=\"#1b3d1c\" stroke-width=\"" << shape.boxWidth() / 30.0 << "\">\n";

    for (const Point &c : plan.centers)
        out << shape.toSvg(c) << '\n';

    out << "</g>\n</g>\n</svg>\n";
}
