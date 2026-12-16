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
    src/Validation.cpp
    src/Circle.cpp
    src/Hexagon.cpp
    src/Triangle.cpp
    src/Garden.cpp
    src/Planner.cpp
    src/ShapeFactory.cpp
    src/InputParser.cpp
    src/Report.cpp
    src/CommandHandler.cpp
    src/FileWriter.cpp
)
target_include_directories(garden_core PUBLIC src)

add_executable(garden src/main.cpp)
target_link_libraries(garden PRIVATE garden_core)

enable_testing()
add_executable(garden_tests tests/tests.cpp)
target_link_libraries(garden_tests PRIVATE garden_core)
add_test(NAME garden_tests COMMAND garden_tests)