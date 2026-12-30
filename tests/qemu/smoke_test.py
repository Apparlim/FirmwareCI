#!/usr/bin/env python3
"""Boot an image in QEMU and read its serial port until the self-test has an answer.

usage: smoke_test.py kernel8.img [machine]     machine is raspi3b unless you say otherwise
"""
import os
import select
import subprocess
import sys
import time

TIMEOUT_S = 20
PASSED, FAILED = b"SELF-TEST PASSED", b"SELF-TEST FAILED"


def boot(image, machine):
    """Everything the firmware printed, up to the answer or the timeout."""
    command = ["qemu-system-aarch64", "-M", machine, "-kernel", image, "-nographic"]
    # QEMU never exits by itself, and it holds back its output if we wait for a whole line.
    qemu = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    output = b""
    deadline = time.monotonic() + TIMEOUT_S
    try:
        while time.monotonic() < deadline and PASSED not in output and FAILED not in output:
            if select.select([qemu.stdout], [], [], 0.2)[0]:
                chunk = os.read(qemu.stdout.fileno(), 1024)
                if not chunk:
                    break  # QEMU stopped
                output += chunk
    finally:
        qemu.kill()
        qemu.wait()
    return output


def main():
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__)
    image = sys.argv[1]
    if not os.path.isfile(image):
        sys.exit(f"no such image: {image}")
    output = boot(image, sys.argv[2] if len(sys.argv) == 3 else "raspi3b")
    print(output.decode(errors="replace").replace("\r", ""))
    if PASSED not in output:
        sys.exit("the firmware reported a failure" if FAILED in output else f"no answer in {TIMEOUT_S} seconds")


main()
