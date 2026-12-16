#pragma once

#include "Garden.h"
#include "Planner.h"
#include "Shape.h"

#include <ostream>

// Kept apart from the calculation, so the same plan can go to the console, a text file or a picture.
void printText(std::ostream &out, const Garden &garden, const Shape &shape,
               bool staggered, bool distribute, const PlantingPlan &plan);

void printSvg(std::ostream &out, const Garden &garden, const Shape &shape,
              const PlantingPlan &plan);
