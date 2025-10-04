#include "VirtualFileSystem.hpp"
#include "Logger.hpp"
#include <iostream>

void VirtualFileSystem::write(const std::string &path, const std::string &data)
{
    files[path] = data;
    Logger::info("Wrote to " + path + ": " + data);
}

std::string VirtualFileSystem::read(const std::string &path) const
{
    auto it = files.find(path);
    if (it != files.end())
    {
        return it->second;
    }
    Logger::error("File not found: " + path);
    return "";
}

void VirtualFileSystem::listFiles() const
{
    Logger::info("Listing virtual files:");
    for (const auto &f : files)
    {
        std::cout << "  " << f.first << " => " << f.second << std::endl;
    }
}
