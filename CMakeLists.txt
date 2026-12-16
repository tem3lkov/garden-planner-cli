cmake_minimum_required(VERSION 3.16)
project(GardenPlanner CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(garden_core
    src/shapes/Validation.cpp
    src/shapes/Circle.cpp
    src/shapes/Hexagon.cpp
    src/shapes/Triangle.cpp
    src/shapes/ShapeFactory.cpp

    src/planning/Garden.cpp
    src/planning/Planner.cpp

    src/cli/InputParser.cpp
    src/cli/Report.cpp
    src/cli/FileWriter.cpp
    src/cli/CommandHandler.cpp
)

target_include_directories(garden_core PUBLIC src/shapes src/planning src/cli)


add_executable(garden src/main.cpp)
target_link_libraries(garden PRIVATE garden_core)

enable_testing()
add_executable(garden_tests
    tests/main.cpp
    tests/test_shapes.cpp
    tests/test_planner.cpp
    tests/test_commands.cpp
)
target_link_libraries(garden_tests PRIVATE garden_core)
add_test(NAME garden_tests COMMAND garden_tests)