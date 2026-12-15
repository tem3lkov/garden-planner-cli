#include "Garden.h"
#include "Validation.h"

Garden::Garden(double width, double height)
    : width(requireSize(width, "Garden width")), height(requireSize(height, "Garden height"))
{
}
