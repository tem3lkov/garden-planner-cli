#include "catch.hpp"

#include "Circle.h"
#include "Garden.h"
#include "Hexagon.h"
#include "Triangle.h"

#include <cmath>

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
