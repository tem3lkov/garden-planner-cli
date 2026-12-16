#pragma once

#include <string>
#include <vector>

// Splits a line into words separated by whitespace.
std::vector<std::string> tokenize(const std::string &line);

double parseNumber(const std::string &text, const std::string &what);

// Cuts long user text, so an error message never echoes a huge input back.
std::string shorten(const std::string &text);

// Accepts "on" or "off".
bool parseOnOff(const std::string &text);
