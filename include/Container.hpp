#pragma once
#include <string>
#include <memory>
#include "VirtualFileSystem.hpp"
#include "ResourceLimiter.hpp"

class Container
{
private:
    std::string id;
    std::unique_ptr<VirtualFileSystem> vfs;
    std::unique_ptr<ResourceLimiter> limiter;
    bool running;

public:
    Container(std::string id);
    void start();
    void stop();
    void exec(const std::string &command);
    std::string getId() const;
    bool isRunning() const;
};
