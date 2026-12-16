#pragma once

#include "Garden.h"
#include "Planner.h"
#include "Shape.h"

#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

// Parse and validate everything into locals before touching the handler state.
// Only non-throwing updates (moving unique_ptr, assigning bools) happen at the end,
// so a failed command leaves existing settings intact.
class CommandHandler
{
public:
    CommandHandler(std::istream &in, std::ostream &out);

    void run();

    void execute(const std::string &line);

private:
    using Args = std::vector<std::string>;

    struct Command
    {
        std::size_t argCount;
        std::string usage;
        std::string description;
    };

    void dispatch(const std::string &name, const Args &args);

    void setGarden(const Args &args);
    void setPlant(const Args &args);
    void setAlternative(const Args &args);
    void setDistribute(const Args &args);
    void show(const Args &args);
    void calculate(const Args &args);
    void save(const Args &args);
    void draw(const Args &args);
    void help(const Args &args);
    void quit(const Args &args);

    PlantingPlan makePlan() const;

    std::istream &in;
    std::ostream &out;
    std::map<std::string, Command> commands;

    std::unique_ptr<Garden> garden;
    std::unique_ptr<Shape> shape;
    bool staggered = false;
    bool distribute = false;
    bool running = true;
};
