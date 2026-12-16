# Garden Planner

Console program that plants bushes in a rectangular garden so that their crowns
(circle, regular hexagon or equilateral triangle) do not overlap and do not leave
the garden. It prints the number of plants, the geometric center of every crown
and the covered area as a percentage of the garden.

## Build and run

Requires a C++17 compiler. With CMake 3.16+:

```
cmake -S . -B build
cmake --build build
./build/garden                       # interactive
./build/garden < examples/demo.txt   # run a script
ctest --test-dir build               # unit tests
```

Without CMake:

```
g++ -std=c++17 -Wall -Wextra -Isrc/shapes -Isrc/planning -Isrc/cli src/main.cpp src/*/*.cpp -o garden
g++ -std=c++17 -Isrc/shapes -Isrc/planning -Isrc/cli tests/*.cpp src/*/*.cpp -o garden_tests
```

## Commands

| Command | Meaning |
|---|---|
| `garden <width> <height>` | garden size in **centimetres**, origin is the bottom-left corner |
| `plant circle <diameter>` | circle crown |
| `plant hexagon <side>` | regular hexagon, flat top and bottom |
| `plant triangle <side>` | equilateral triangle pointing up |
| `alternative on\|off` | staggered rows, circles only |
| `distribute on\|off` | spread the plants so the outer ones touch the borders |
| `show` | current settings |
| `calculate` | print count, centers and covered area |
| `save <file>` | write the same results to a text file |
| `draw <file.svg>` | picture of the garden, open it in a browser |
| `help`, `exit` | |

Lines starting with `#` are comments, so scripts can be documented.

## Sample output

```
> garden 200 100
Garden set.
> plant circle 50
Plant set.
> calculate
Garden: 200.00 x 100.00 cm
Plant: circle, diameter 50.00 cm | alternative: off | distribute: off
Number of plants: 8
Covered area: 78.54 %
Centers (x, y):
  1: (25.00, 25.00)
  2: (75.00, 25.00)
  3: (125.00, 25.00)
  4: (175.00, 25.00)
  5: (25.00, 75.00)
  6: (75.00, 75.00)
  7: (125.00, 75.00)
  8: (175.00, 75.00)
```

## Decisions

* **Units** - centimetres, decimal numbers allowed (`12.5`). A decimal comma is rejected.
* **Sizes** - circle by diameter, hexagon and triangle by side.
* **Geometric center** - for the triangle this is the centroid, `h/3` above the base,
  not the middle of its bounding box.
* **Standard arrangement** - the bounding boxes of the crowns form a grid that starts
  in the bottom-left corner. The free space stays on the right and at the top.
* **Alternative arrangement** - circles only. Rows are `d*sqrt(3)/2` apart and every
  second row is shifted by `d/2`. It is not always better: for a garden 380 x 250 and
  d = 76 it gives 14 plants against 15 in the grid. The program does what the user chose.
* **Even distribution** - the free space is shared equally between the plants. If only
  one plant fits in a direction, it is centered. Distribution never changes the count.
  With the alternative arrangement only the rows are spread (bottom to top); inside a row
  the circles stay next to each other, so they still sit exactly over the gaps below.
* **Hexagons and triangles** are not nested into each other. The task marks that layout
  as not allowed, so they use the same grid of boxes as the circles.
* **Plant bigger than the garden** - valid input, the result is 0 plants.
* **Limit** - at most 1 000 000 plants, otherwise an error (protects the memory).

## Structure

```
src/
  main.cpp
  shapes/                 the crowns of the plants
    Point.h               x, y
    Shape.h               abstract crown: area, bounding box, center in the box
    Circle / Hexagon / Triangle
    Validation            allowed sizes (0.1 - 1e9 cm)
  planning/               the garden and the layouts
    Garden                validated garden size
    Planner               grid, staggered and distributed layouts (no input/output)
  cli/                    everything the user sees
    CommandHandler        command table, main loop, keeps the settings
    InputParser           strict parsing of numbers and on/off
    ShapeFactory          creates a shape from its name
    Report                text and SVG output
    FileWriter            writes the results to a file
tests/
  catch.hpp               Catch2 v2.13.10, single header
  main.cpp                main() of Catch2, compiled once
  TestHelpers.h           shared checks: inside the garden, no overlaps, reading files
  test_shapes.cpp         formulas and size validation
  test_planner.cpp        the layouts
  test_commands.cpp       commands, parsing, files
examples/                 demo.txt and broken_input.txt
```

## Error handling

Every command validates all of its arguments before it changes anything, so a wrong
command leaves the settings as they were (strong exception guarantee). Errors are
reported and the program continues. The end of the input (Ctrl+D / Ctrl+Z) ends the
program normally. `examples/broken_input.txt` lists the wrong inputs that were tried.
