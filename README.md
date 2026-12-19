# spdlog DLT sink

A small C++ example that sends [spdlog](https://github.com/gabime/spdlog) messages
to the COVESA/GENIVI DLT daemon. The sink implementation is in
[`src/dltsink.hpp`](src/dltsink.hpp), and [`dlt_example.cpp`](dlt_example.cpp)
is a runnable smoke test.

## Prerequisites

The example requires CMake, a C++ compiler, spdlog, and the Automotive DLT
packages.

On Ubuntu 24.04 or the provided dev container:

```bash
sudo apt update
sudo apt install -y build-essential cmake libdlt-dev dlt-daemon dlt-tools libspdlog-dev
```

## Build

From the repository root:

```bash
cmake -S . -B build
cmake --build build --parallel
```

The executable is `build/dlt_example`.

## Run a smoke test

DLT needs a daemon receiving messages and a DLT receiver displaying them.
Open two terminals in the repository workspace.

### Terminal 1: start the receiver

Start the daemon if it is not already running:

```bash
dlt-daemon -d
```

Then receive and print DLT traffic:

```bash
dlt-receive -a localhost
```

Keep this command running while executing the test.

### Terminal 2: run the example

```bash
./build/dlt_example
```

A successful test shows the following application and context in the receiver:

- Application ID: `TAPP`
- Context ID: `TES1`
- SPDLOG text such as `Anas 15`
- The welcome message `Welcome to spdlog!`
- A direct DLT error message

The order of output depends on the timing of DLT startup and receiving.

## Using the dev container

The repository includes a VS Code dev container with the required packages
installed. Open the repository in VS Code, run **Dev Containers: Reopen in
Container**, and follow the build and smoke-test steps above.

## Troubleshooting

### CMake cannot find Automotive DLT or spdlog

Make sure both development packages are installed:

```bash
sudo apt install libdlt-dev libspdlog-dev
```

If CMake was configured before installing a package, delete the build directory
and configure again:

```bash
rm -rf build
cmake -S . -B build
```

### No messages appear

Confirm that the daemon is running and that the receiver is connected to
`localhost`:

```bash
pgrep dlt-daemon
dlt-receive -a localhost
```

It is also valid to start the DLT system service instead of running
`dlt-daemon -d` directly:

```bash
sudo systemctl start dlt
```
