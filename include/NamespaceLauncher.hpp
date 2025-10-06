// include/NamespaceLauncher.hpp
#pragma once

#include <string>
#include <vector>
#include <sys/types.h>

/**
 * NamespaceLauncher
 * -----------------
 * Creates a lightweight container process using Linux namespaces.
 * Requires root (or appropriate capabilities) for most namespace types.
 */
class NamespaceLauncher
{
public:
    struct LaunchConfig
    {
        std::string rootfs;                // path to container root filesystem
        std::vector<std::string> command;  // command to exec inside
        std::string hostname = "minicont"; // default container hostname
        bool newNetwork = false;           // whether to include CLONE_NEWNET
    };

    // Launch the container; returns PID of the namespace "init" process or -1 on error
    pid_t launch(const LaunchConfig &config);

    // Wait for a launched container to exit
    void wait(pid_t pid);
};
