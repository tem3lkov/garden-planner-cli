// Tests for the layouts: grid, staggered circles and even distribution.
#include "catch.hpp"
#include "TestHelpers.h"

#include "Circle.h"
#include "Garden.h"
#include "Hexagon.h"
#include "Planner.h"
#include "Triangle.h"

#include <algorithm>
#include <cmath>
#include <vector>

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

TEST_CASE("Staggered circles in a very narrow garden")
{
    // 70 < 1.5 * 50, so a moved row has no room: normal rows, nothing lost.
    const PlantingPlan plan = Planner::plan(Garden(70, 200), Circle(50), true);
    REQUIRE(plan.centers.size() == 4);
    REQUIRE(noCircleOverlap(50, plan));
}

TEST_CASE("Staggered and distributed circles touch all four borders")
{
    const Garden g(420, 250);
    const PlantingPlan plan = Planner::plan(g, Circle(76), true, true);

    REQUIRE(plan.centers.size() == 15);
    double minX = plan.centers[0].x;
    double maxX = plan.centers[0].x;
    for (const Point &c : plan.centers)
    {
        minX = std::min(minX, c.x);
        maxX = std::max(maxX, c.x);
    }
    REQUIRE(minX == Approx(38));        // touches the left border
    REQUIRE(maxX == Approx(420 - 38));  // touches the right border
    REQUIRE(plan.centers.back().y == Approx(250 - 38)); // and the top
    REQUIRE(allInside(g, Circle(76), plan));
    REQUIRE(noCircleOverlap(76, plan));
}

TEST_CASE("Staggered and distributed in a very narrow garden: one centered column")
{
    const PlantingPlan plan = Planner::plan(Garden(70, 200), Circle(50), true, true);
    REQUIRE(plan.centers.size() == 4);
    REQUIRE(plan.centers[0].x == Approx(35));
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

    // A few more sizes for every shape.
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

TEST_CASE("Staggered and distributed with a single circle is centered, not NaN")
{
    const PlantingPlan plan = Planner::plan(Garden(90, 60), Circle(50), true, true);
    REQUIRE(plan.centers.size() == 1);
    REQUIRE(plan.centers[0].x == Approx(45));
    REQUIRE(plan.centers[0].y == Approx(30));
}
