# VPN

Windows only: the code uses Winsock (`ws2_32`).

## Requirements

- [CMake](https://cmake.org/) 3.16 or newer
- A C compiler, either of:
  - GCC from [MSYS2](https://www.msys2.org/) (UCRT64 or MinGW64), plus [Ninja](https://ninja-build.org/) or MinGW Make
  - Visual Studio / Build Tools with the "Desktop development with C++" workload

## Build

From the project folder:

```powershell
cmake -S . -B build -G Ninja
```

```powershell
cmake --build build
```

This puts `udprecv.exe` and `udpsend.exe` in `build\`.

With Visual Studio instead of GCC, leave out `-G Ninja`, and the executables land in `build\Debug\` (or `build\Release\` with `cmake --build build --config Release`).

For an optimized GCC build, configure with `-DCMAKE_BUILD_TYPE=Release`.

## Run

Open two terminals. In the first, start the receiver on a port:

```powershell
.\build\udprecv.exe 9000
```

In the second, send it a message:

```powershell
.\build\udpsend.exe 127.0.0.1 9000 "hello"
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
Remove-Item -Recurse -Force build
```
