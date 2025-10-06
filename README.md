# 🧱 MiniContainer
*A lightweight educational container runtime written in modern C++20.*

---

## 📘 Overview

**MiniContainer** is a learning-oriented project that explores core systems programming concepts in Linux:

- In-memory filesystems  
- Process isolation with **Linux namespaces**  
- Minimal runtime-style container launcher (PID, UTS, mount, IPC namespaces)  
- Modular, object-oriented C++ design with **CMake**  
- Portable build layout for experimentation and extension  

This project started as an **in-memory filesystem simulator**, then evolved into a **lightweight container runtime** leveraging real Linux kernel primitives (`clone(2)`, `chroot(2)`, `mount(2)`).

---

## 🚀 Evolution Timeline

| Stage | Description |
|-------|--------------|
| **1. In-Memory Filesystem** | Implemented custom C++ classes to simulate files, directories, and permissions in RAM. |
| **2. CLI Interface** | Added a small command-line interface to create, list, and delete virtual files. |
| **3. NamespaceLauncher** | Introduced Linux namespaces via `clone(2)`, isolating processes in new PID, mount, UTS, and IPC namespaces. |
| **4. MiniContainer Runtime** | Combined previous stages into a runtime that can `launch` isolated processes inside a minimal root filesystem. |
| **5. Fedora Support** | Adapted filesystem setup, SELinux considerations, and dependencies for Fedora/RHEL-based distributions. |

---

## 🏗️ Project Structure

```
MiniContainer/
├── CMakeLists.txt          # Build configuration (C++20, modular)
├── include/
│   └── NamespaceLauncher.hpp  # Namespace management interface
├── src/
│   ├── NamespaceLauncher.cpp  # Implementation of namespace isolation
│   └── main.cpp               # Entry point & CLI interface
├── build/                    # CMake build directory (generated)
└── README.md                 # Project documentation
```

---

## ⚙️ Requirements

### 🧰 System
- **Fedora 38+** (tested)
- Linux kernel ≥ 5.4 with namespaces enabled
- Root privileges (for full namespace control)

### 🧱 Dependencies
Installed via `dnf`:
```bash
sudo dnf install gcc-c++ cmake make busybox-static bash coreutils
```

### 🧩 Optional (for testing or development)
- `gdb` — debugging namespace behavior  
- `strace` — tracing system calls  
- `lsof` — inspecting mounts and processes  

---

## 🔧 Build Instructions

```bash
git clone https://github.com/<yourname>/MiniContainer.git
cd MiniContainer

mkdir -p build && cd build
cmake ..
make
```

The binary will be available at:
```
build/bin/minicontainer
```

---

## 🧰 Local Setup (Fedora)

Because Fedora enforces **SELinux**, you should avoid using `/tmp` for the rootfs.

### 1️⃣ Create a root filesystem directory

#### Option 1 – using BusyBox (simplest)
```bash
sudo mkdir -p /var/lib/minicontainer/rootfs/{bin,proc}
sudo cp /usr/sbin/busybox /var/lib/minicontainer/rootfs/bin/
sudo ln -s busybox /var/lib/minicontainer/rootfs/bin/sh
```

#### Option 2 – using Bash and system libraries
```bash
sudo mkdir -p /var/lib/minicontainer/rootfs/{bin,lib64,proc}
sudo cp /bin/bash /var/lib/minicontainer/rootfs/bin/
ldd /bin/bash  # list dependencies
sudo cp /lib64/{libreadline.so.8,libtinfo.so.6,libc.so.6,ld-linux-x86-64.so.2}     /var/lib/minicontainer/rootfs/lib64/
```

### 2️⃣ SELinux considerations

If you get “permission denied” during `mount` or `chroot`, either:

```bash
sudo setenforce 0  # temporarily disable SELinux
```
or relabel your rootfs:
```bash
sudo chcon -R -t container_file_t /var/lib/minicontainer/rootfs
```

---

## 🧪 Running MiniContainer

Example:
```bash
sudo ./bin/minicontainer /var/lib/minicontainer/rootfs /bin/sh
```

Expected output:
```
Container PID: 30127
/ # hostname
minicontainer
/ # ps
PID   USER  COMMAND
1     root  sh
```

You are now in a **new PID, mount, UTS, and IPC namespace** — a lightweight container!

---

## 🧩 Design Notes

- **Namespace isolation:** Implemented with `clone(2)` and flags:
  ```
  CLONE_NEWPID | CLONE_NEWUTS | CLONE_NEWNS | CLONE_NEWIPC
  ```
- **Filesystem setup:** Each container has a private `/proc` mount inside its chrooted rootfs.
- **Process lifecycle:** Parent waits on child PID (container init).
- **Extensibility:** Class design allows integrating user namespaces, networking (veth pairs), and cgroups later.

---

## 🧱 Future Extensions

| Feature | Description |
|----------|--------------|
| **User namespaces** | Allow unprivileged container creation (map host UID/GID). |
| **Network namespaces** | Attach veth pairs, configure virtual interfaces. |
| **Cgroups integration** | Enforce CPU/memory limits. |
| **Signal handling / PID 1 reaping** | Make container “init” process handle child zombies. |
| **Config file support** | Launch containers via YAML/JSON definitions. |
| **Rootfs builder** | Automate rootfs creation (using BusyBox or `dnf --installroot`). |

---

## 🧠 Educational Takeaways

MiniContainer demonstrates:

- Practical use of **Linux namespaces** (PID, mount, UTS, IPC)
- System call–level process creation with `clone`
- Mount propagation control (`MS_PRIVATE`)
- Filesystem isolation via `chroot`
- Integration of C++ object-oriented design with low-level systems programming

---

## 👩‍💻 Example Development Workflow

1. Implement or modify subsystem (e.g. `NamespaceLauncher`)
2. Rebuild:
   ```bash
   cd build && make
   ```
3. Launch a container:
   ```bash
   sudo ./bin/minicontainer /var/lib/minicontainer/rootfs /bin/sh
   ```
4. Observe isolation:
   ```bash
   ps
   hostname
   mount | grep proc
   ```

---

## 🧭 References

- [`man 2 clone`](https://man7.org/linux/man-pages/man2/clone.2.html)  
- [`man 2 unshare`](https://man7.org/linux/man-pages/man2/unshare.2.html)  
- [`man 2 setns`](https://man7.org/linux/man-pages/man2/setns.2.html)  
- [LWN.net: Namespaces in operation](https://lwn.net/Articles/531114/)  
- [Container Internals (Red Hat Developer Blog)](https://developers.redhat.com/blog/category/containers)

---

## License 📜
[MIT](./LICENSE) © 2025 Bruno Maio