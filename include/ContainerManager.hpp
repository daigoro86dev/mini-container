#pragma once
#include <map>
#include <memory>
#include "Container.hpp"

class ContainerManager
{
private:
    std::map<std::string, std::shared_ptr<Container>> containers;

public:
    std::shared_ptr<Container> createContainer();
    void startContainer(const std::string &id);
    void stopContainer(const std::string &id);
    void listContainers() const;
    std::shared_ptr<Container> getContainer(const std::string &id);
};
