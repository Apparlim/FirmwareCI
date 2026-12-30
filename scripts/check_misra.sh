#!/usr/bin/env bash
# Cppcheck, with its MISRA C:2012 addon. Fails on anything it finds.
#
# Two advisory rules are switched off on purpose:
#   11.4  no casts between integers and pointers. A hardware register is an integer address.
#   15.5  one return per function. The early returns here are the argument checks.
set -euo pipefail
cd "$(dirname "$0")/.."

for board in BOARD_PI3 BOARD_PI4; do
    cppcheck --std=c99 --enable=warning,style,performance,portability --addon=misra \
        --suppress=missingIncludeSystem --suppress=misra-c2012-11.4 --suppress=misra-c2012-15.5 \
        --inline-suppr --error-exitcode=1 --quiet \
        -D"$board" -Isrc -Isrc/include -Isrc/drivers src
done
echo "cppcheck and its MISRA addon found nothing"
