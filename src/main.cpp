#include "CommandHandler.h"

#include <iostream>

int main()
{
    CommandHandler handler(std::cin, std::cout);
    handler.run();
    return 0;
}
