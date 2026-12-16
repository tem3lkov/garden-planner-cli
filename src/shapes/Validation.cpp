#include "Validation.h"

#include <stdexcept>

// Set limits so we keep calculations from overflow
constexpr double MIN_SIZE = 0.1; // 1mm
constexpr double MAX_SIZE = 1e9; // 10 000km

double requireSize(double value, const std::string &what)
{
    if (!(value >= MIN_SIZE && value <= MAX_SIZE))
        throw std::invalid_argument(what + " must be between 0.1 and 1000000000 cm.");
    return value;
}
