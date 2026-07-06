# Implementation Plan: Driver Piezo Autónomo ("Ligou, Tocou")

**Branch**: `001-piezo-autonomous-driver` | **Date**: 2026-07-06 | **Spec**: `specs/001-piezo-autonomous-driver/spec.md`

**Input**: Feature specification from `specs/001-piezo-autonomous-driver/spec.md`

**Note**: This plan follows the stm32-dp-piezo constitution v1.1.0 (Product Behavior "Ligou, Tocou" + Piezo Drive Contract TIM1).

## Summary

Firmware bare-metal para STM32G030F6Px: ao energizar (+24 V), executa boot seguro (GPIO PA7/PA8 em repouso),
configura TIM1 em PWM complementar a 40 kHz, aplica soft-start de duty (5 → 10 → 25 → 50 %) e entra em super-loop
contínuo — sem UART. O estágio de potência RZ7899-MS é acionado por TIM1_CH1/TIM1_CH1N em PA8/PA7, com dead-time
de ~300 ns em BDTR, conforme constituição v1.1.0 e spec da feature.

## Technical Context

**Language/Version**: C11 (host stub e firmware STM32G0)

**Primary Dependencies**:

- STM32CubeG0 HAL/CMSIS (a ser importado via export STM32CubeMX em `sdk/stm32-dp-piezo/`)
- Toolchain `arm-none-eabi-gcc` para build de dispositivo
- `cmake` para orquestração de build (host stub já configurado)

**Storage**: N/A em v1 (sem NVS/persistência; compatível com constituição VI)

**Testing**:

- Build stub atual: `cmake -B build -S . && cmake --build build`
- Após CubeMX: build de dispositivo via CMake e `arm-none-eabi-gcc`
- Validação obrigatória em hardware real (SC-001–SC-004), com osciloscópio e medição de corrente

**Target Platform**:

- MCU: STM32G030F6Px (Cortex-M0+, TSSOP-20)
- Hardware: `hw-dp-piezo/04. Projeto/ST` (variante ST v0.0.1)
- Ponte H: RZ7899-MS
- Alimentação de potência: +24 V

**Project Type**: Embedded firmware bare-metal, super-loop único (sem RTOS)

**Performance Goals**:

- Freq. de excitação estável em 40 kHz (erro limitado pela árvore de clock gerada pelo CubeMX)
- Tempo até vibração/atomização útil ≤ 500 ms após alimentação mínima (SC-001)
- Partida sem estalo mecânico audível em ≥ 10 ciclos de ligar/desligar (SC-002)

**Constraints**:

- Sysclk 64 MHz (HSI 16 MHz + PLL)
- Dead-time TIM1 entre 200–500 ns (300 ns nominal)
- Nenhuma interface de comunicação ativa em v1 (UART fora de escopo)
- TIM1 CH1/CH1N mapeado fixamente para PA8/PA7

**Scale/Scope**:

- Abrange US1–US3 da spec: operação autónoma ao energizar, partida segura e validação de fabricação sem interface digital
- Não inclui watchdog, ADC ou telemetria; estas capacidades exigem spec/plan/tasks próprios

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

Para esta feature, os seguintes gates da constituição v1.1.0 devem ser satisfeitos:

- [x] TIM1 complementary PWM (`CH1`/`CH1N`) e BDTR dead-time (200–500 ns) definidos no plano (300 ns nominal)
- [x] Ordem de boot seguro mantida: GPIO safe → 64 MHz clock → TIM1 configurado mas OFF → soft-start → super-loop
- [x] Soft-start (MUST) completado antes de atingir ciclo de trabalho de 50 % em regime
- [x] ARR/CCR1 derivados de 64 MHz para obter 40 kHz (`PSC=0`, `ARR=1599`, `CCR1=800`)
- [x] Pinagem PA8/PA7 (`PWM.CH1P`/`PWM.CH1N`) preservada, conforme KiCad ST e FR-008 da spec
- [x] Passos de validação em hardware real descritos em `quickstart.md` (vibração, corrente, ausência de estalo)
- [x] UART/comm desabilitados em v1 (sem initialização de PA9/PA10)

**Complexity Tracking**: não há violações da constituição; a arquitetura permanece um super-loop simples com driver isolado.

## Project Structure

### Documentation (this feature)

```text
specs/001-piezo-autonomous-driver/
├── plan.md              # Este arquivo
├── research.md          # Decisões TIM1/clock/dead-time/soft-start/CubeMX
├── data-model.md        # Estados do dispositivo e structs de configuração
├── quickstart.md        # Guia de validação em hardware (SC-001–SC-004)
└── contracts/           # Contratos técnicos
    ├── hardware-timing.md
    └── piezo-driver-api.md
```

### Source Code (repository root)

```text
components/
  domain/
    piezo_state.h
    piezo_state.c
  drivers/
    piezo/
      piezo_driver.h
      piezo_driver.c
      piezo_config.h
  platform/
    stm32g0/
      board.h          # aliases PA8/PA7 como PWM.CH1P/N
      clock.c          # init de clock 64 MHz (ou integração com CubeMX)
      delay.c          # delay em ms para soft-start (SysTick)
      gpio_safe.c      # saída segura de PA7/PA8 antes de AF

main/
  main.c               # orquestra boot seguro, chama driver e entra em super-loop

sdk/stm32-dp-piezo/
  ...                  # export STM32CubeMX (pré-requisito para build de dispositivo)
```

**Structure Decision**: Reutilizar layout previsto no `README.md` (domain/drivers/platform/main/sdk),
evitando misturar lógica de domínio com detalhes HAL, em linha com a constituição (Princípio IV).

## Complexity Tracking

Nenhuma violação de complexidade adicionada por esta feature. Se, durante a implementação,
for necessário introduzir RTOS, máquinas de estado adicionais ou mais timers, o plan deverá
ser emendado com justificativas explícitas aqui.
