# Home IoT Custom

Initial C++ scaffold for analyzing captured home-device RS-485 traffic and,
once its protocol is known, building a controller.

## Requirements

- CMake 3.16 or newer
- A C++17 compiler

## Build and test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Applications

`iot485analyzer` accepts hexadecimal bytes as one argument or from standard
input. Bytes may be contiguous or separated by whitespace:

```sh
./build/iot485analyzer "01 0A FF"
printf '01 0A FF\n' | ./build/iot485analyzer
```

It reports the byte count, normalized hexadecimal data, and printable ASCII.
This is a raw-capture inspection tool, not a decoder for a particular device
protocol. The protocol's framing, checksums, and command meanings must be
established from captures before they can be decoded or used for control.

`homeiotapp` is the controller entry point. It currently reports that no device
protocol or control commands are configured; it does not communicate with
hardware.