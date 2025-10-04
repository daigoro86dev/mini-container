#pragma once

class ResourceLimiter
{
private:
    int cpuLimit;    // e.g., percentage
    int memoryLimit; // in MB

public:
    ResourceLimiter(int cpu = 50, int memory = 256);
    void applyLimits();
    void printLimits() const;
};
