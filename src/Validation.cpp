#include "Validation.h"

#include <stdexcept>

double requireSize(double value, const std::string &what)
{
    if (!(value >= MIN_SIZE && value <= MAX_SIZE))
        throw std::invalid_argument(what + " must be between 0.1 and 1000000000см = 10km");
    return value;
}
