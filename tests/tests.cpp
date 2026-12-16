#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "Circle.h"
#include "Garden.h"
#include "Hexagon.h"
#include "Planner.h"
#include "Triangle.h"

#include "CommandHandler.h"
#include "FileWriter.h"
#include "InputParser.h"
#include "ShapeFactory.h"

#include <cmath>
#include <vector>
#include <sstream>
#include <string>

// Small tolerance for rounding errors with decimals
const double EPS = 1e-7;

// Rule: no plant sticks out of the garden.
bool allInside(const Garden &garden, const Shape &shape, const PlantingPlan &plan)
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
bool noBoxOverlap(const Shape &shape, const PlantingPlan &plan)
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
bool noCircleOverlap(double diameter, const PlantingPlan &plan)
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

std::string readFile(const std::string& path)
{
    std::ifstream file(path);
    std::stringstream content;
    content << file.rdbuf();
    return content.str();
}

// Counts how many times 'part' appears in 'text'.
std::size_t countOf(const std::string& text, const std::string& part)
{
    std::size_t count = 0;
    for (std::size_t pos = text.find(part); pos != std::string::npos; pos = text.find(part, pos + 1))
        count++;
    return count;
}

// One axis: how many plants fit and where they start
TEST_CASE("fitCount: how many plants fit in one row")
{
    REQUIRE(Planner::fitCount(380, 76, 76) == 5); // 5 * 76 = 380, exact fit
    REQUIRE(Planner::fitCount(400, 76, 76) == 5); // 20 cm are left over
    REQUIRE(Planner::fitCount(3, 3, 3) == 1);     // exactly one
    REQUIRE(Planner::fitCount(2, 3, 3) == 0);     // the plant is bigger than the row

    // 0.3 / 0.1 gives 2.9999999..., EPS turns it into 3.
    REQUIRE(Planner::fitCount(0.3, 0.1, 0.1) == 3);
}

TEST_CASE("positions: where every plant in a row starts")
{
    const std::vector<double> xs = Planner::positions(380, 76, 76);

    REQUIRE(xs.size() == 5);
    REQUIRE(xs[0] == Approx(0));
    REQUIRE(xs[1] == Approx(76));
    REQUIRE(xs[4] == Approx(304));
}

// Shapes

TEST_CASE("Shape formulas")
{
    // Expected values worked out by hand

    // Hexagon: width 2a, height a*sqrt(3), area 3*sqrt(3)/2 * a^2.
    const Hexagon hexagon(10);
    REQUIRE(hexagon.boxWidth() == Approx(20));
    REQUIRE(hexagon.boxHeight() == Approx(17.3205));
    REQUIRE(hexagon.area() == Approx(259.8076));

    // Triangle: height a*sqrt(3)/2, area a * h / 2,
    // center at h/3 above the base
    const Triangle triangle(10);
    REQUIRE(triangle.boxHeight() == Approx(8.6603));
    REQUIRE(triangle.area() == Approx(43.3013));
    REQUIRE(triangle.centerInBox().y == Approx(2.88675));

    // Circle with diameter 20: area pi * 10^2.
    const Circle circle(20);
    REQUIRE(circle.area() == Approx(314.1593));
}

// Standard arrangement - garden 380 x 250

TEST_CASE("Circles in a grid")
{
    const Garden garden(380, 250);
    const Circle circle(76);
    const PlantingPlan plan = Planner::plan(garden, circle);

    REQUIRE(plan.centers.size() == 15); // 5 columns x 3 rows

    // The first center is half a diameter from the left and from the bottom.
    REQUIRE(plan.centers[0].x == Approx(38));
    REQUIRE(plan.centers[0].y == Approx(38));

    // 15 circles of area pi*38^2 in a garden of 380*250 = 71.63 %.
    REQUIRE(plan.coveragePercent == Approx(71.63).epsilon(0.001));

    REQUIRE(allInside(garden, circle, plan));
    REQUIRE(noCircleOverlap(76, plan));
}

TEST_CASE("Hexagons in a grid")
{
    const Garden garden(380, 250);
    const Hexagon hexagon(30); // box 60 x 51.96
    const PlantingPlan plan = Planner::plan(garden, hexagon);

    REQUIRE(plan.centers.size() == 24); // 6 columns x 4 rows

    // The first center is in the middle of the first box: (30, 25.98).
    REQUIRE(plan.centers[0].x == Approx(30));
    REQUIRE(plan.centers[0].y == Approx(15 * std::sqrt(3.0)));

    REQUIRE(allInside(garden, hexagon, plan));
    REQUIRE(noBoxOverlap(hexagon, plan));
}

TEST_CASE("Triangles in a grid")
{
    const Garden garden(380, 250);
    const Triangle triangle(50); // box 50 x 43.3
    const PlantingPlan plan = Planner::plan(garden, triangle);

    REQUIRE(plan.centers.size() == 35); // 7 columns x 5 rows

    // The first center is at (a/2, h/3).
    REQUIRE(plan.centers[0].x == Approx(25));
    REQUIRE(plan.centers[0].y == Approx(triangle.boxHeight() / 3));

    REQUIRE(allInside(garden, triangle, plan));
    REQUIRE(noBoxOverlap(triangle, plan));
}

// Edge cases

TEST_CASE("Plant bigger than the garden gives zero plants, not an error")
{
    const PlantingPlan plan = Planner::plan(Garden(10, 10), Circle(20));

    REQUIRE(plan.centers.empty());
    REQUIRE(plan.coveragePercent == Approx(0));
}

TEST_CASE("Too many plants give a clear error instead of running out of memory")
{
    REQUIRE_THROWS(Planner::plan(Garden(1e6, 1e6), Circle(0.5)));
    REQUIRE_THROWS(Planner::plan(Garden(1e9, 1e9), Circle(0.1)));
}

TEST_CASE("The biggest and the smallest allowed sizes still give a normal result")
{
    const PlantingPlan huge = Planner::plan(Garden(1e9, 1e9), Circle(1e9));
    REQUIRE(huge.centers.size() == 1);
    REQUIRE(std::isfinite(huge.coveragePercent));

    const PlantingPlan tiny = Planner::plan(Garden(0.1, 0.1), Triangle(0.1));
    REQUIRE(tiny.centers.size() == 1);
    REQUIRE(std::isfinite(tiny.coveragePercent));
}

TEST_CASE("Invalid sizes are rejected")
{
    REQUIRE_THROWS(Garden(0, 10));
    REQUIRE_THROWS(Garden(-1, 10));
    REQUIRE_THROWS(Garden(0.09, 10)); // below 0.1 cm
    REQUIRE_THROWS(Garden(10, 2e9));  // above 1e9 cm
    REQUIRE_THROWS(Garden(10, std::nan("")));
    REQUIRE_THROWS(Garden(HUGE_VAL, 10));

    REQUIRE_THROWS(Circle(0));
    REQUIRE_THROWS(Hexagon(-3));
    REQUIRE_THROWS(Triangle(std::nan("")));
}

TEST_CASE("Staggered circles")
{
    // 4 rows fit staggered (row pitch 43.3) where only 3 fit in the grid.
    const Garden g(380, 180);
    const Circle c(50);
    const PlantingPlan grid = Planner::plan(g, c);
    const PlantingPlan staggered = Planner::plan(g, c, true);

    REQUIRE(grid.centers.size() == 7 * 3);
    REQUIRE(staggered.centers.size() == 4 * 7); // 380 has room for 7 in the shifted row too
    REQUIRE(staggered.coveragePercent > grid.coveragePercent);
    REQUIRE(allInside(g, c, staggered));
    REQUIRE(noCircleOverlap(50, staggered));
    REQUIRE(staggered.centers[7].x - staggered.centers[0].x == Approx(25)); // shifted by d/2

    // Narrower garden: the shifted row has one circle less.
    const PlantingPlan narrow = Planner::plan(Garden(360, 180), c, true);
    REQUIRE(narrow.centers.size() == 7 + 6 + 7 + 6);
    REQUIRE(noCircleOverlap(50, narrow));

    // Staggered is not always better: 14 plants against 15.
    REQUIRE(Planner::plan(Garden(380, 250), Circle(76), true).centers.size() == 14);
}

TEST_CASE("Staggered arrangement is only for circles")
{
    const Garden g(100, 100);
    REQUIRE_THROWS(Planner::plan(g, Hexagon(10), true));
    REQUIRE_THROWS(Planner::plan(g, Triangle(10), true));
}

TEST_CASE("Even distribution")
{
    const Garden g(500, 440);
    const Circle c(76); // 6 x 5, free space on the right and at the top
    const PlantingPlan p = Planner::plan(g, c, false, true);

    REQUIRE(p.centers.size() == 30);
    REQUIRE(p.centers.front().x == Approx(38));
    REQUIRE(p.centers.front().y == Approx(38));
    REQUIRE(p.centers.back().x == Approx(500 - 38));
    REQUIRE(p.centers.back().y == Approx(440 - 38));
    REQUIRE(p.centers[1].x - p.centers[0].x == Approx(p.centers[5].x - p.centers[4].x)); // equal gaps
    REQUIRE(allInside(g, c, p));
    REQUIRE(noCircleOverlap(76, p));

    // Only one plant fits vertically -> it is centered.
    const PlantingPlan single = Planner::plan(Garden(100, 50), Circle(40), false, true);
    REQUIRE(single.centers.size() == 2);
    REQUIRE(single.centers[0].y == Approx(25));
}

TEST_CASE("Even distribution never loses plants")
{
    const Garden g(380, 250);

    // Staggered + distributed: same number of circles, spread only top to bottom.
    const PlantingPlan tight = Planner::plan(g, Circle(50), true, false);
    const PlantingPlan spread = Planner::plan(g, Circle(50), true, true);
    REQUIRE(tight.centers.size() == 35);
    REQUIRE(spread.centers.size() == 35);
    REQUIRE(allInside(g, Circle(50), spread));
    REQUIRE(noCircleOverlap(50, spread));
    REQUIRE(spread.centers.front().y == Approx(25));      // first row touches the bottom
    REQUIRE(spread.centers.back().y == Approx(250 - 25)); // last row touches the top

    for (double size : {7.0, 33.0, 61.5, 120.0})
    {
        const Circle c(size);
        const Hexagon hx(size);
        const Triangle t(size);

        REQUIRE(Planner::plan(g, c, false, true).centers.size() == Planner::plan(g, c).centers.size());
        REQUIRE(Planner::plan(g, c, true, true).centers.size() ==
                Planner::plan(g, c, true, false).centers.size());
        REQUIRE(noCircleOverlap(size, Planner::plan(g, c, true, true)));
        REQUIRE(Planner::plan(g, hx, false, true).centers.size() == Planner::plan(g, hx).centers.size());
        REQUIRE(noBoxOverlap(hx, Planner::plan(g, hx, false, true)));
        REQUIRE(Planner::plan(g, t, false, true).centers.size() == Planner::plan(g, t).centers.size());
        REQUIRE(allInside(g, t, Planner::plan(g, t, false, true)));
    }
}

TEST_CASE("Parsing user input")
{
    REQUIRE(parseNumber("12.5", "x") == Approx(12.5));
    REQUIRE(parseNumber("1e2", "x") == Approx(100));
    REQUIRE(parseNumber(".5", "x") == Approx(0.5));
    REQUIRE(parseNumber("+5", "x") == Approx(5));
    REQUIRE(parseNumber("-0", "x") == Approx(0));

    REQUIRE_THROWS(parseNumber("12abc", "x"));
    REQUIRE_THROWS(parseNumber("12,5", "x"));
    REQUIRE_THROWS(parseNumber("", "x"));
    REQUIRE_THROWS(parseNumber("abc", "x"));
    REQUIRE_THROWS(parseNumber("nan", "x"));
    REQUIRE_THROWS(parseNumber("inf", "x"));
    REQUIRE_THROWS(parseNumber("infinity", "x"));
    REQUIRE_THROWS(parseNumber("1e999", "x"));
    REQUIRE_THROWS(parseNumber("1e", "x"));
    REQUIRE_THROWS(parseNumber("1-2", "x"));
    REQUIRE_THROWS(parseNumber("--5", "x"));
    REQUIRE_THROWS(parseNumber("-", "x"));

    REQUIRE(parseOnOff("on"));
    REQUIRE_FALSE(parseOnOff("off"));
    REQUIRE_THROWS(parseOnOff("yes"));

    REQUIRE(tokenize("  garden \t 10   20 ").size() == 3);
    REQUIRE(tokenize("garden 10 20\r").size() == 3);
    REQUIRE(shorten(std::string(1000, 'x')).size() < 40);
    REQUIRE_THROWS(makeShape("square", 10));
}

TEST_CASE("A failed command does not change the settings")
{
    std::istringstream in;
    std::ostringstream out;
    CommandHandler h(in, out);

    h.execute("garden 100 80");
    h.execute("plant circle 20");

    REQUIRE_THROWS(h.execute("garden 50 abc"));   // bad number
    REQUIRE_THROWS(h.execute("garden -5 10"));    // invalid size
    REQUIRE_THROWS(h.execute("plant square 10")); // unknown shape
    REQUIRE_THROWS(h.execute("plant circle 0"));  // invalid size
    REQUIRE_THROWS(h.execute("garden 10"));       // wrong number of arguments
    REQUIRE_THROWS(h.execute("fly"));             // unknown command
    REQUIRE_THROWS(h.execute("alternative maybe"));

    out.str("");
    h.execute("calculate");
    REQUIRE(out.str().find("Garden: 100.00 x 80.00") != std::string::npos);
    REQUIRE(out.str().find("Number of plants: 20") != std::string::npos);

    // Alternative + hexagon is rejected, the settings stay usable.
    h.execute("plant hexagon 10");
    h.execute("alternative on");
    REQUIRE_THROWS(h.execute("calculate"));
    h.execute("alternative off");
    REQUIRE_NOTHROW(h.execute("calculate"));
}

TEST_CASE("Commands before the garden and the plant are set")
{
    std::istringstream in;
    std::ostringstream out;
    CommandHandler h(in, out);

    REQUIRE_THROWS(h.execute("calculate"));
    h.execute("garden 10 10");
    REQUIRE_THROWS(h.execute("calculate"));
    REQUIRE_NOTHROW(h.execute(""));
    REQUIRE_NOTHROW(h.execute("# comment"));
}

TEST_CASE("The main loop survives errors and stops at the end of the input")
{
    std::istringstream in("garden 100 100\nplant circle abc\nplant circle 50\nnonsense\ncalculate\n");
    std::ostringstream out;
    CommandHandler h(in, out);

    h.run();

    REQUIRE(out.str().find("Error: Size must be a number") != std::string::npos);
    REQUIRE(out.str().find("Error: Unknown command") != std::string::npos);
    REQUIRE(out.str().find("Number of plants: 4") != std::string::npos);
}

TEST_CASE("writeFile writes exactly the given text")
{
    writeFile("test_output.txt", "line 1\nline 2\n");
    REQUIRE(readFile("test_output.txt") == "line 1\nline 2\n");

    writeFile("test_output.txt", "new");
    REQUIRE(readFile("test_output.txt") == "new");

    std::remove("test_output.txt");
}

TEST_CASE("Writing to a folder that does not exist fails")
{
    REQUIRE_THROWS(writeFile("no_such_dir/xyz/result.txt", "data"));
}

TEST_CASE("save writes the same text as calculate")
{
    std::istringstream in;
    std::ostringstream out;
    CommandHandler h(in, out);

    h.execute("garden 380 250");
    h.execute("plant circle 76");

    out.str("");
    h.execute("calculate");
    const std::string onScreen = out.str();

    h.execute("save test_results.txt");
    REQUIRE(readFile("test_results.txt") == onScreen);

    std::remove("test_results.txt");
}

TEST_CASE("draw writes an SVG picture with one shape per plant")
{
    std::istringstream in;
    std::ostringstream out;
    CommandHandler h(in, out);

    h.execute("garden 380 250");
    h.execute("plant circle 76");
    h.execute("draw test_circles.svg");
    const std::string circles = readFile("test_circles.svg");
    REQUIRE(circles.find("<svg") == 0);           // starts as an SVG file
    REQUIRE(countOf(circles, "<circle") == 15);   // one circle per plant

    h.execute("plant hexagon 30");
    h.execute("draw test_hexagons.svg");
    REQUIRE(countOf(readFile("test_hexagons.svg"), "<polygon") == 24);

    std::remove("test_circles.svg");
    std::remove("test_hexagons.svg");
}