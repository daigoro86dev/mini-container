#include "CLI.hpp"
#include "Logger.hpp"
#include <sstream>
#include <iostream>
#include <vector>

CLI::CLI() : running(true) {}

void CLI::run()
{
    Logger::info("MiniContainer CLI ready. Type 'help' for commands.");

    std::string input;
    while (running)
    {
        std::cout << "> ";
        if (!std::getline(std::cin, input))
            break; // EOF / Ctrl-D

        if (input.empty())
            continue;
        handleCommand(input);
    }

    Logger::info("CLI exited.");
}

void CLI::handleCommand(const std::string &input)
{
    std::istringstream iss(input);
    std::string cmd;
    iss >> cmd;

    if (cmd == "help")
    {
        std::cout << "Available commands:\n"
                  << "  create               - Create a new container\n"
                  << "  start <id>           - Start a container\n"
                  << "  stop <id>            - Stop a container\n"
                  << "  exec <id> <command>  - Execute command in container\n"
                  << "  list                 - List all containers\n"
                  << "  exit                 - Exit the program\n";
    }
    else if (cmd == "create")
    {
        auto container = manager.createContainer();
        std::cout << "Created container with ID: " << container->getId() << std::endl;
    }
    else if (cmd == "start")
    {
        std::string id;
        iss >> id;
        if (id.empty())
        {
            Logger::error("Usage: start <id>");
            return;
        }
        manager.startContainer(id);
    }
    else if (cmd == "stop")
    {
        std::string id;
        iss >> id;
        if (id.empty())
        {
            Logger::error("Usage: stop <id>");
            return;
        }
        manager.stopContainer(id);
    }
    else if (cmd == "exec")
    {
        std::string id;
        iss >> id;
        if (id.empty())
        {
            Logger::error("Usage: exec <id> <command>");
            return;
        }
        std::string command;
        std::getline(iss, command);
        if (!command.empty() && command.front() == ' ')
            command.erase(command.begin()); // trim leading space

        auto container = manager.getContainer(id);
        if (!container)
            return;

        container->exec(command);
    }
    else if (cmd == "list")
    {
        manager.listContainers();
    }
    else if (cmd == "exit" || cmd == "quit")
    {
        running = false;
    }
    else
    {
        Logger::error("Unknown command: " + cmd);
    }
}
