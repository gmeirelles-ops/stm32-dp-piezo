# STM32Cube export — stm32-dp-piezo

Device firmware for **STM32G030F6Px** is built from an STM32CubeMX / STM32CubeIDE
project exported into this directory.

## Expected layout (after CubeMX generation)

```text
sdk/stm32-dp-piezo/
  CMakeLists.txt          # or Makefile from CubeIDE
  Core/
  Drivers/
  startup_stm32g030f6px.s
  STM32G030F6Px_FLASH.ld
```

## CubeMX checklist (required before device binary)

1. MCU: **STM32G030F6Px**, package TSSOP20
2. SYSCLK: **64 MHz** (HSI + PLL)
3. TIM1: CH1 (PA8) + CH1N (PA7), PWM1, ARR=1599, PSC=0, dead-time ~300 ns
4. Do **not** enable UART1 (PA9/PA10) in v1
5. Generate CMake project; copy export here
6. Set `STM32_CUBE_PATH` to this directory and build from repo root

Status: **export pending** — application code in `components/` is ready; device link depends on this step.

## Toolchain

- `arm-none-eabi-gcc` (GNU Arm Embedded Toolchain)
- Optional: `st-flash` or OpenOCD + ST-Link for programming (requires explicit authorization in `AGENTS.md`)

Until export exists, use the host stub at the repository root:

```bash
cmake -B build -S .
cmake --build build
```
