#pragma once

#include <string>

// Throws std::invalid_argument if value is not between boundaries
double requireSize(double value, const std::string &what);
