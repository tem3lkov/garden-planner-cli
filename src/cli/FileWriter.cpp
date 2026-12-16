#include "FileWriter.h"

#include <fstream>
#include <stdexcept>

void writeFile(const std::string &path, const std::string &content)
{
    std::ofstream file(path);
    if (!file)
        throw std::runtime_error("Cannot open '" + path + "' for writing.");

    file << content;
    file.close(); 
    if (!file)
        throw std::runtime_error("Failed while writing '" + path + "'.");
}
