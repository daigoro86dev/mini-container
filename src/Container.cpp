#include "Container.hpp"
#include "Logger.hpp"
#include <iostream>
#include <string>

Container::Container(std::string id)
    : id(std::move(id)),
      vfs(std::make_unique<VirtualFileSystem>()),
      limiter(std::make_unique<ResourceLimiter>(50, 256)),
      running(false) {}

void Container::start()
{
    if (running)
    {
        Logger::error("Container " + id + " is already running.");
        return;
    }

    limiter->applyLimits();
    running = true;
    Logger::info("Container " + id + " started.");
}

void Container::stop()
{
    if (!running)
    {
        Logger::error("Container " + id + " is not running.");
        return;
    }

    running = false;
    Logger::info("Container " + id + " stopped.");
}

void Container::exec(const std::string &command)
{
    if (!running)
    {
        Logger::error("Cannot exec in stopped container " + id);
        return;
    }

    Logger::info("Executing in container " + id + ": " + command);
    // Simulate command execution: you could later extend this with std::system() or your own command parser
    if (command.rfind("echo ", 0) == 0)
    {
        std::cout << command.substr(5) << std::endl;
    }
    else
    {
        Logger::info("Command '" + command + "' simulated.");
    }
}

std::string Container::getId() const { return id; }

bool Container::isRunning() const { return running; }
