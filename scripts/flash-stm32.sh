#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="${ROOT}/build-stm/stm32-dp-piezo.bin"
ADDR="0x08000000"

"${ROOT}/scripts/usb-stlink-perms.sh"

if [[ ! -f "$BIN" ]]; then
    echo "Binário não encontrado: $BIN"
    echo "Rode: export STM32_CUBE_PATH=${ROOT}/sdk/stm32-dp-piezo && cmake -B build-stm -S . -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi-toolchain.cmake && cmake --build build-stm"
    exit 1
fi

exec st-flash --connect-under-reset write "$BIN" "$ADDR"
