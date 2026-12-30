# FirmwareCI

[![firmware](https://github.com/Apparlim/FirmwareCI/actions/workflows/firmware.yml/badge.svg)](https://github.com/Apparlim/FirmwareCI/actions/workflows/firmware.yml)

A small program for the Raspberry Pi that runs with no operating system, and a pipeline that boots it on every push. No board needed: GitHub starts it in QEMU, reads its serial port and waits for the self-test to answer.

Web projects get this kind of checking for free. Code that needs a board on the desk usually doesn't.

```
FIRMWARE BOOT OK
board: Raspberry Pi 3
ring buffer: ok
command parser: ok
SELF-TEST PASSED
```

That is the whole output of a boot. If the last line says `FAILED`, or nothing comes within 20 seconds, the build is red.

## What happens on a push

| Job | What it does | What it catches |
|---|---|---|
| check | clang-format, then Cppcheck with its MISRA C:2012 addon | risky C, before it runs |
| unit-tests | builds the ring buffer and the command parser for a PC, with AddressSanitizer on | reads and writes outside an array |
| boot | builds for the Pi 3, boots it in QEMU, then builds the Pi 4 image | a wrong address, a bad linker script, startup code that never reaches `main` |

The same source files go into the firmware and into the unit tests. In the first version the tests had their own copy of the ring buffer, so they would have passed however broken the real one was.

To see whether the checks do anything, I broke the code on purpose:

| Broken on purpose | Unit tests | Boot |
|---|---|---|
| parser accepts a payload bigger than its buffer | fails | passes |
| parser doesn't check how much data arrived | fails | passes |
| ring buffer never says it's full | fails | passes |
| wrong address for the serial port | passes | fails |

Neither would have been enough alone.

## Run it

On Ubuntu 24.04:

```bash
sudo apt-get install cmake gcc-aarch64-linux-gnu qemu-system-arm cppcheck
git clone https://github.com/Apparlim/FirmwareCI
cd FirmwareCI

./scripts/run_qemu.sh        # build for the Pi 3 and boot it
./scripts/check_misra.sh     # static analysis

cmake -S . -B build/host -DENABLE_HOST_TESTS=ON
cmake --build build/host
ctest --test-dir build/host
```

For a Pi 4 image:

```bash
cmake -S . -B build/pi4 -DCMAKE_TOOLCHAIN_FILE=$PWD/cmake/aarch64-none-elf.cmake -DBOARD=pi4
cmake --build build/pi4      # writes build/pi4/kernel8.img
```

## How it boots

The Pi loads `kernel8.img` at `0x80000` and jumps to it. [`startup.s`](src/startup.s) sets the stack pointer, fills `.bss` with zeros because C expects that, and calls `main`. From there it's the serial port, the two self-tests, and sleep.

The Pi 3 and Pi 4 have the same serial hardware at different addresses, `0x3F201000` and `0xFE201000`. `BOARD` picks one. An image for the wrong board doesn't crash. It just says nothing.

## Limits

- CI boots the Pi 3 build only. The QEMU in Ubuntu 24.04 has no Pi 4, so that image is built but not run.
- Don't expect it to work on a real board. It doesn't connect the serial port to the GPIO pins yet, and a real Pi needs that before you'd see any text.
- The MISRA addon covers a part of the rules, and I switched off two advisory ones, 11.4 and 15.5. The reasons are in [`check_misra.sh`](scripts/check_misra.sh). This is not MISRA compliance.
- The program does nothing useful yet. It's there to give the pipeline something real to test.

Next would be the GPIO setup, then reading commands from the serial port instead of from an array.

## Files

```
src/startup.s, linker.ld     first instructions and memory layout
src/main.c                   self-tests
src/drivers/uart.c           serial port
src/lib/                     ring buffer and command parser, no hardware
tests/unit/                  run on a PC
tests/qemu/smoke_test.py     boots an image and waits for the answer
```

MIT, see [LICENSE](LICENSE).
