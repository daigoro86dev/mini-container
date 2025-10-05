#include "ContainerManager.hpp"
#include "Logger.hpp"
#include <iostream>
#include <random>
#include <sstream>

static std::string generateId()
{
    static std::mt19937 rng{std::random_device{}()};
    static std::uniform_int_distribution<int> dist(0, 15);
    std::stringstream ss;
    for (int i = 0; i < 8; ++i)
        ss << std::hex << dist(rng);
    return ss.str();
}

std::shared_ptr<Container> ContainerManager::createContainer()
{
    std::string id = generateId();
    auto container = std::make_shared<Container>(id);
    containers[id] = container;
    Logger::info("Created container with ID: " + id);
    return container;
}

void ContainerManager::startContainer(const std::string &id)
{
    auto it = containers.find(id);
    if (it != containers.end())
    {
        it->second->start();
    }
    else
    {
        Logger::error("Container not found: " + id);
    }
}

void ContainerManager::stopContainer(const std::string &id)
{
    auto it = containers.find(id);
    if (it != containers.end())
    {
        it->second->stop();
    }
    else
    {
        Logger::error("Container not found: " + id);
    }
}

void ContainerManager::listContainers() const
{
    Logger::info("Listing all containers:");
    for (const auto &[id, container] : containers)
    {
        std::cout << "  ID: " << id
                  << " | Status: " << (container->isRunning() ? "Running" : "Stopped")
                  << std::endl;
    }
}

std::shared_ptr<Container> ContainerManager::getContainer(const std::string &id)
{
    auto it = containers.find(id);
    if (it != containers.end())
    {
        return it->second;
    }
    Logger::error("Container not found: " + id);
    return nullptr;
}
