#!/usr/bin/env bash
# Build for the Pi 3 and boot it in QEMU.
set -euo pipefail
cd "$(dirname "$0")/.."

cmake -S . -B build/pi3 -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/aarch64-none-elf.cmake" -DBOARD=pi3
cmake --build build/pi3
python3 tests/qemu/smoke_test.py build/pi3/kernel8.img
