#include "CommandHandler.h"
#include "FileWriter.h"
#include "InputParser.h"
#include "Report.h"
#include "ShapeFactory.h"

#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <sstream>

CommandHandler::CommandHandler(std::istream &in, std::ostream &out)
    : in(in), out(out)
{
    this->commands = {
        {"garden", {2, "garden <width> <height>", "set the garden size in cm"}},
        {"plant", {2, "plant <circle|hexagon|triangle> <size>", "circle: diameter, others: side (cm)"}},
        {"alternative", {1, "alternative <on|off>", "staggered rows, circles only (Fig. 1b)"}},
        {"distribute", {1, "distribute <on|off>", "spread the plants to touch the borders (Fig. 4)"}},
        {"show", {0, "show", "print the current settings"}},
        {"calculate", {0, "calculate", "print count, centers and covered area"}},
        {"save", {1, "save <file>", "write the results to a text file"}},
        {"draw", {1, "draw <file.svg>", "write a picture of the garden (open it in a browser)"}},
        {"help", {0, "help", "list the commands"}},
        {"exit", {0, "exit", "quit the program"}},
    };
}

void CommandHandler::run()
{
    this->out << "Garden planner. Units are centimetres. Type 'help' for the commands.\n";

    std::string line;
    while (this->running)
    {
        this->out << "> " << std::flush;
        if (!std::getline(this->in, line))
        {
            this->out << '\n'; // finish the line after the "> " prompt
            break;
        }

        try
        {
            execute(line);
        }
        catch (const std::exception &e)
        {
            this->out << "Error: " << e.what() << '\n';
        }
        catch (...)
        {
            this->out << "Error: unexpected problem.\n";
        }
    }
}

void CommandHandler::execute(const std::string &line)
{
    Args tokens = tokenize(line);
    if (tokens.empty() || tokens[0][0] == '#')
        return;

    const auto it = this->commands.find(tokens[0]);
    if (it == this->commands.end())
        throw std::invalid_argument("Unknown command '" + shorten(tokens[0]) + "'. Type 'help'.");

    const Command &command = it->second;
    const std::string name = tokens[0];
    tokens.erase(tokens.begin());

    if (tokens.size() != command.argCount)
        throw std::invalid_argument("Wrong number of arguments. Usage: " + command.usage);

    dispatch(name, tokens);
}

void CommandHandler::dispatch(const std::string &name, const Args &args)
{
    if (name == "garden")
        setGarden(args);
    else if (name == "plant")
        setPlant(args);
    else if (name == "alternative")
        setAlternative(args);
    else if (name == "distribute")
        setDistribute(args);
    else if (name == "show")
        show(args);
    else if (name == "calculate")
        calculate(args);
    else if (name == "save")
        save(args);
    else if (name == "draw")
        draw(args);
    else if (name == "help")
        help(args);
    else if (name == "exit")
        quit(args);
    else
        throw std::logic_error("Command '" + name + "' has no method in dispatch().");
}

void CommandHandler::setGarden(const Args &args)
{
    const double width = parseNumber(args[0], "Width");
    const double height = parseNumber(args[1], "Height");

    this->garden = std::make_unique<Garden>(width, height);
    this->out << "Garden set.\n";
}

void CommandHandler::setPlant(const Args &args)
{
    const double size = parseNumber(args[1], "Size");
    this->shape = makeShape(args[0], size);
    this->out << "Plant set.\n";

    // The alternative arrangement is only for circles, so a new shape may switch it off.
    if (this->staggered && !this->shape->supportsStaggeredRows())
    {
        this->staggered = false;
        this->out << "Alternative arrangement turned off (circles only).\n";
    }
}

void CommandHandler::setAlternative(const Args &args)
{
    const bool on = parseOnOff(args[0]);
    if (on && this->shape && !this->shape->supportsStaggeredRows())
        throw std::invalid_argument("The alternative arrangement is only allowed for circles.");

    this->staggered = on;
    this->out << "Alternative arrangement " << args[0] << ".\n";
}

void CommandHandler::setDistribute(const Args &args)
{
    this->distribute = parseOnOff(args[0]);
    this->out << "Even distribution " << args[0] << ".\n";
}

void CommandHandler::show(const Args &)
{
    this->out << std::fixed << std::setprecision(2) << "Garden: ";
    if (this->garden)
        this->out << this->garden->getWidth() << " x " << this->garden->getHeight() << " cm\n";
    else
        this->out << "not set\n";

    this->out << "Plant: ";
    if (this->shape)
        this->out << this->shape->name() << ", " << this->shape->sizeName() << ' '
                  << this->shape->size() << " cm\n";
    else
        this->out << "not set\n";

    this->out               << "Alternative: " << (this->staggered ? "on" : "off") << '\n'
              << "Distribute: " << (this->distribute ? "on" : "off") << '\n';
}

PlantingPlan CommandHandler::makePlan() const
{
    if (!this->garden)
        throw std::runtime_error("Set the garden first: garden <width> <height>");
    if (!this->shape)
        throw std::runtime_error("Set the plant first: plant <circle|hexagon|triangle> <size>");

    return Planner::plan(*this->garden, *this->shape, this->staggered, this->distribute);
}

void CommandHandler::calculate(const Args &)
{
    const PlantingPlan plan = makePlan();
    printText(this->out, *this->garden, *this->shape, this->staggered, this->distribute, plan);
}

void CommandHandler::save(const Args &args)
{
    const PlantingPlan plan = makePlan();
    std::ostringstream text;
    printText(text, *this->garden, *this->shape, this->staggered, this->distribute, plan);
    writeFile(args[0], text.str());
    this->out << "Results saved to " << args[0] << ".\n";
}

void CommandHandler::draw(const Args &args)
{
    const PlantingPlan plan = makePlan();
    std::ostringstream svg;
    printSvg(svg, *this->garden, *this->shape, plan);
    writeFile(args[0], svg.str());
    this->out << "Picture saved to " << args[0] << ".\n";
}

void CommandHandler::help(const Args &)
{
    for (const auto &entry : this->commands)
        this->out << "  " << entry.second.usage << "\n      " << entry.second.description << '\n';
}

void CommandHandler::quit(const Args &)
{
    this->running = false;
    this->out << "Bye.\n";
}
