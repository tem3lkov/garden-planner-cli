#pragma once 

#include <string>

// Set limits so we keep calculations from overflow
constexpr double MIN_SIZE = 0.1; // 1mm
constexpr double MAX_SIZE = 1e9; // 10 000km

// Throws std::invalid_argument if value is not between boundaries
double requireSize(double value, const std::string& what);
