#include "catch.hpp"
#include "TestHelpers.h"

#include "CommandHandler.h"
#include "FileWriter.h"
#include "InputParser.h"
#include "ShapeFactory.h"

#include <cstdio>
#include <sstream>
#include <string>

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
    REQUIRE(tokenize("garden 10 20\r").size() == 3); // Windows line ending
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

    // The old settings must still be in place.
    out.str("");
    h.execute("calculate");
    REQUIRE(out.str().find("Garden: 100.00 x 80.00") != std::string::npos);
    REQUIRE(out.str().find("Number of plants: 20") != std::string::npos);

    // Alternative + hexagon is rejected, the settings stay usable.
    h.execute("plant hexagon 10");
    REQUIRE_THROWS(h.execute("alternative on"));
    REQUIRE_NOTHROW(h.execute("calculate"));
}

TEST_CASE("A new plant that is not a circle turns the alternative arrangement off")
{
    std::istringstream in;
    std::ostringstream out;
    CommandHandler h(in, out);

    h.execute("garden 100 100");
    h.execute("plant circle 20");
    h.execute("alternative on");
    h.execute("plant hexagon 10");
    REQUIRE(out.str().find("Alternative arrangement turned off") != std::string::npos);
    REQUIRE_NOTHROW(h.execute("calculate"));
    REQUIRE(out.str().find("Plant: hexagon, side 10.00 cm | alternative: off") != std::string::npos);
}

TEST_CASE("Commands before the garden and the plant are set")
{
    std::istringstream in;
    std::ostringstream out;
    CommandHandler h(in, out);

    REQUIRE_THROWS(h.execute("calculate"));
    h.execute("garden 10 10");
    REQUIRE_THROWS(h.execute("calculate"));  // plant still missing
    REQUIRE_NOTHROW(h.execute(""));          // empty line is ignored
    REQUIRE_NOTHROW(h.execute("# comment")); // comment is ignored
}

TEST_CASE("The main loop survives errors and stops at the end of the input")
{
    std::istringstream in("garden 100 100\nplant circle abc\nplant circle 50\nnonsense\ncalculate\n");
    std::ostringstream out;
    CommandHandler h(in, out);

    h.run(); // must stop at the end of the input without 'exit'

    REQUIRE(out.str().find("Error: Size must be a number") != std::string::npos);
    REQUIRE(out.str().find("Error: Unknown command") != std::string::npos);
    REQUIRE(out.str().find("Number of plants: 4") != std::string::npos);
}

TEST_CASE("writeFile writes exactly the given text")
{
    writeFile("test_output.txt", "line 1\nline 2\n");
    REQUIRE(readFile("test_output.txt") == "line 1\nline 2\n");

    // Writing again replaces the old content.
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
    REQUIRE(circles.find("<svg") == 0);         // starts as an SVG file
    REQUIRE(countOf(circles, "<circle") == 15); // one circle per plant

    h.execute("plant hexagon 30");
    h.execute("draw test_hexagons.svg");
    REQUIRE(countOf(readFile("test_hexagons.svg"), "<polygon") == 24);

    std::remove("test_circles.svg");
    std::remove("test_hexagons.svg");
}

TEST_CASE("draw keeps exact numbers in a very long garden")
{
    std::istringstream in;
    std::ostringstream out;
    CommandHandler h(in, out);

    h.execute("garden 1000000 50");
    h.execute("plant circle 7.3");
    h.execute("draw test_long.svg");
    const std::string svg = readFile("test_long.svg");
    REQUIRE(svg.find("e+") == std::string::npos); // no 1e+06
    REQUIRE(svg.find("viewBox=\"0 0 1000000 50\"") != std::string::npos);

    std::remove("test_long.svg");
}
