// src/main.cpp
#include "NamespaceLauncher.hpp"
#include <iostream>

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        std::cerr << "Usage: " << argv[0] << " <rootfs> <command> [args...]\n";
        return 1;
    }

    NamespaceLauncher launcher;
    NamespaceLauncher::LaunchConfig cfg;
    cfg.rootfs = argv[1];
    cfg.hostname = "minicontainer";
    cfg.newNetwork = false;
    for (int i = 2; i < argc; ++i)
        cfg.command.emplace_back(argv[i]);

    pid_t pid = launcher.launch(cfg);
    if (pid < 0)
    {
        std::cerr << "Launch failed.\n";
        return 1;
    }

    std::cout << "Container PID: " << pid << std::endl;
    launcher.wait(pid);
    return 0;
}
