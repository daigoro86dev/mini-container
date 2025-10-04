#include "ContainerManager.hpp"
#include "Logger.hpp"

int main()
{
    Logger::info("=== MiniContainer starting ===");

    ContainerManager manager;
    auto c1 = manager.createContainer();

    manager.startContainer(c1->getId());
    c1->exec("echo Hello from container!");
    c1->exec("ls /");
    manager.listContainers();

    manager.stopContainer(c1->getId());
    manager.listContainers();

    Logger::info("=== MiniContainer shutting down ===");
    return 0;
}
