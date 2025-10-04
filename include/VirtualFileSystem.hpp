#pragma once
#include <string>
#include <unordered_map>

class VirtualFileSystem
{
private:
    std::unordered_map<std::string, std::string> files;

public:
    void write(const std::string &path, const std::string &data);
    std::string read(const std::string &path) const;
    void listFiles() const;
};
