// src/NamespaceLauncher.cpp
#define _GNU_SOURCE
#include "NamespaceLauncher.hpp"

#include <sched.h>
#include <sys/mount.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <cstring>
#include <iostream>

namespace
{
    constexpr int STACK_SIZE = 1024 * 1024;

    void die(const char *msg)
    {
        std::cerr << msg << ": " << strerror(errno) << std::endl;
        _exit(1);
    }

    void mount_proc(const std::string &newroot)
    {
        std::string procPath = newroot + "/proc";
        mkdir(procPath.c_str(), 0555);
        if (mount("proc", procPath.c_str(), "proc", MS_NOEXEC | MS_NOSUID | MS_NODEV, nullptr) != 0)
            die("mount /proc failed");
    }

    // static child function for clone()
    int child_func(void *arg)
    {
        auto *cfg = reinterpret_cast<NamespaceLauncher::LaunchConfig *>(arg);

        if (!cfg->hostname.empty() &&
            sethostname(cfg->hostname.c_str(), cfg->hostname.size()) != 0)
            die("sethostname failed");

        if (mount(nullptr, "/", nullptr, MS_REC | MS_PRIVATE, nullptr) != 0)
            die("make mount private failed");

        mount_proc(cfg->rootfs);

        if (chroot(cfg->rootfs.c_str()) != 0)
            die("chroot failed");
        if (chdir("/") != 0)
            die("chdir failed");

        std::vector<char *> execArgs;
        for (auto &s : cfg->command)
            execArgs.push_back(const_cast<char *>(s.c_str()));
        execArgs.push_back(nullptr);

        execvp(execArgs[0], execArgs.data());
        die("execvp failed");
        return 0;
    }
} // namespace

pid_t NamespaceLauncher::launch(const LaunchConfig &cfg)
{
    void *stack = malloc(STACK_SIZE);
    if (!stack)
    {
        std::cerr << "Failed to allocate stack\n";
        return -1;
    }
    void *stackTop = static_cast<char *>(stack) + STACK_SIZE;

    int flags = SIGCHLD | CLONE_NEWPID | CLONE_NEWUTS | CLONE_NEWNS | CLONE_NEWIPC;
    if (cfg.newNetwork)
        flags |= CLONE_NEWNET;

    auto *arg = new LaunchConfig(cfg);
    pid_t pid = clone(child_func, stackTop, flags, arg);
    if (pid == -1)
    {
        std::cerr << "clone() failed: " << strerror(errno) << std::endl;
        free(stack);
        delete arg;
        return -1;
    }

    // parent returns immediately (you can optionally track this PID)
    return pid;
}

void NamespaceLauncher::wait(pid_t pid)
{
    int status;
    if (waitpid(pid, &status, 0) == -1)
    {
        std::cerr << "waitpid failed: " << strerror(errno) << std::endl;
        return;
    }
    if (WIFEXITED(status))
        std::cout << "Container exited with code " << WEXITSTATUS(status) << "\n";
    else if (WIFSIGNALED(status))
        std::cout << "Container killed by signal " << WTERMSIG(status) << "\n";
}
