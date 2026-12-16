#pragma once

#include "Shape.h"

#include <memory>
#include <string>

std::unique_ptr<Shape> makeShape(const std::string &kind, double size);
