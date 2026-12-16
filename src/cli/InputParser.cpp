#include "InputParser.h"

#include <cmath>
#include <sstream>
#include <stdexcept>

std::vector<std::string> tokenize(const std::string &line)
{
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token)
        tokens.push_back(token);
    return tokens;
}

std::string shorten(const std::string &text)
{
    const std::size_t MAX_LENGTH = 30;
    return text.size() <= MAX_LENGTH ? text : text.substr(0, MAX_LENGTH) + "...";
}

double parseNumber(const std::string &text, const std::string &what)
{
    std::istringstream stream(text);
    double value = 0.0;
    char extra = 0;

    if (!(stream >> value) || stream >> extra || !std::isfinite(value))
        throw std::invalid_argument(what + " must be a number, got '" + shorten(text) + "'.");

    return value;
}

bool parseOnOff(const std::string &text)
{
    if (text == "on")
        return true;
    if (text == "off")
        return false;
    throw std::invalid_argument("Expected 'on' or 'off', got '" + shorten(text) + "'.");
}
