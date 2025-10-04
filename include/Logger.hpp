#pragma once
#include <string>
#include <iostream>

class Logger
{
public:
    static void info(const std::string &msg);
    static void error(const std::string &msg);
};
