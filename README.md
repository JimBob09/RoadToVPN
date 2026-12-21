# VPN

Windows only: the code uses Winsock (`ws2_32`).

## Requirements

- [CMake](https://cmake.org/) 3.16 or newer
- A C compiler, either of:
  - GCC from [MSYS2](https://www.msys2.org/) (UCRT64 or MinGW64), plus [Ninja](https://ninja-build.org/) or MinGW Make
  - Visual Studio / Build Tools with the "Desktop development with C++" workload

## Layout

Each step of the project has its own numbered folder, such as `1. UDP Send and Recieve`. Every `.c` file in a step folder is built as its own program, named after the file, into that step's `build\` folder. New `.c` files are picked up on the next build, with no CMake changes.

A step whose programs need more than one `.c` file each can have its own `CMakeLists.txt`, which CMake then uses for that step instead.

## Build

All commands run from the project root. Configure once:

```powershell
cmake -S . -B build -G Ninja
```

Build every step:

```powershell
cmake --build build
```

Or build one step, e.g. step 1:

```powershell
cmake --build build --target step1
```

Programs land in each step's own `build\` folder, e.g. `1. UDP Send and Recieve\build\udprecv.exe`. With Visual Studio instead of GCC, leave out `-G Ninja`.

For an optimized GCC build, configure with `-DCMAKE_BUILD_TYPE=Release`.

## Run

Open two terminals in the project root. In the first, start the receiver on a port:

```powershell
& ".\1. UDP Send and Recieve\build\udprecv.exe" 9000
```

In the second, send it a message:

```powershell
& ".\1. UDP Send and Recieve\build\udpsend.exe" 127.0.0.1 9000 "hello"
```

The receiver prints something like:

```
Listening for UDP datagrams on port 9000...
Received 6 bytes from 127.0.0.1:54321: "hello"
```

then exits. The byte count includes the trailing `\0` that `udpsend` sends.

To send between two machines, run `udprecv` on one and point `udpsend` at its IP address. Windows Firewall may ask you to allow `udprecv.exe` the first time it listens.

## Usage

```
udprecv <port>
udpsend <peer_ip> <peer_port> <message>
```

## Clean

```powershell
Remove-Item -Recurse -Force build, "*\build"
```
