#pragma once
#include "ContainerManager.hpp"
#include <string>

class CLI
{
private:
    ContainerManager manager;
    bool running;

    void handleCommand(const std::string &input);

public:
    CLI();
    void run();
};
