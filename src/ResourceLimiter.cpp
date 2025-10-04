#include "ResourceLimiter.hpp"
#include "Logger.hpp"
#include <iostream>

ResourceLimiter::ResourceLimiter(int cpu, int memory)
    : cpuLimit(cpu), memoryLimit(memory) {}

void ResourceLimiter::applyLimits()
{
    Logger::info("Applying resource limits: CPU " + std::to_string(cpuLimit) +
                 "%, Memory " + std::to_string(memoryLimit) + "MB");
}

void ResourceLimiter::printLimits() const
{
    std::cout << "CPU Limit: " << cpuLimit << "%, "
              << "Memory Limit: " << memoryLimit << "MB" << std::endl;
}
