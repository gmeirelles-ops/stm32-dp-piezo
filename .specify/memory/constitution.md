<!--
Sync Impact Report
- Version change: 1.0.0 → 1.1.0 (MINOR)
- Added sections: Product Behavior — "Ligou, Tocou"; Piezo Drive Contract (TIM1)
- Modified principles: I (hardware contracts expanded), III (v1 diagnostics scope),
  IV (super-loop architecture), VI (v1 no persistence note)
- Removed from deferred: piezo driver strategy
- Still deferred: exact PWM.CH1P/CH1N pin map (KiCad), exact dead-time (ns),
  STM32CubeMX export, watchdog/power modes; UART explicitly out of scope v1
- Templates: plan-template.md ✅ updated; README.md ✅ updated;
  spec-template.md ⚠ unchanged; tasks-template.md ⚠ unchanged; AGENTS.md ✅ updated
-->

# stm32-dp-piezo Constitution

## Core Principles

### I. Hardware Contracts Are Stable

GPIO pinout, electrical function, bootstrapping constraints, bus frequency, clock tree,
flash layout, persistent storage schema, communication protocol fields, diagnostic codes
and peripheral configuration (ADC, timers, UART, etc.) are compatibility contracts. They
MUST NOT change without explicit requirement in `spec.md`, `plan.md` and `tasks.md`,
documented rationale, migration impact and validation plan.

Hardware reference: `hw-dp-piezo/04. Projeto/ST` (MCU **STM32G030F6Px**, TSSOP-20).

Piezo and power-stage contracts (v1) include:

- **TIM1** complementary PWM on `TIM_CHANNEL_1` and `TIM_CHANNEL_1N` driving **RZ7899-MS**
  H-bridge inputs (`PWM.CH1P`, `PWM.CH1N`)
- System clock **64 MHz**
- Resonance frequency **40 kHz** (`PIEZO_RESONANCE_HZ = 40000`) as compile-time constant
- Steady-state duty cycle **50%** (`CCR1 = ARR / 2`)
- Dead-time in **BDTR** within **200–500 ns** (exact value ratified in spec/plan)

### II. Spec First, Code Second

Feature work follows the Spec Kit flow: constitution, specify, clarify when useful,
checklist, plan, tasks and implement. Specification, planning and task-generation phases
MUST NOT implement code. Implementation MUST follow approved `spec.md`, `plan.md` and
`tasks.md`; if implementation reveals a requirement, architecture or hardware-contract
change, update the Spec Kit artifacts before continuing.

### III. Field Diagnosability Is Required

Firmware MUST produce actionable diagnostics for real hardware and field support when
practical. Peripheral, power, sensor/actuator and communication failures MUST expose
stable codes or structured states when a diagnostic channel exists, preserve technical
causes in logs and avoid leaking secrets.

**v1 scope:** this product is autonomous ("Ligou, Tocou") with **no UART or other
communication interface**. Primary field validation is hardware observation: piezo
vibration amplitude, supply current profile, and absence of audible/mechanical snap at
power-on. Structured UART diagnostic codes are out of scope until a future feature
introduces a communication channel.

### IV. Embedded Clean Architecture, Pragmatically Applied

Application/domain logic MUST remain separated from STM32 HAL/CMSIS and board details
where practical. Protocol owns payloads and framing, drivers own hardware access,
storage owns persistence compatibility, and `platform/stm32g0` owns target-specific
init and tick hooks. Abstractions MUST reduce real coupling, improve tests or clarify
lifecycle.

For v1, domain logic is a **super-loop** after safe boot; piezo driver code belongs in
`components/drivers/`, platform init in `components/platform/stm32g0/`, and `main/`
orchestrates boot sequence then enters the loop.

### V. Validation Before Done

Every code change MUST be validated with the strongest practical check available. Until
STM32Cube export exists, `cmake --build build` (host stub) is the default gate. After
device toolchain integration, `arm-none-eabi-gcc` device build is mandatory for firmware
changes. If hardware behavior changes, define hardware validation steps in spec/tasks and
report what still requires real-device testing.

`st-flash`, `openocd` program/erase, destructive option-byte changes and destructive
operations on real hardware MUST NOT run without explicit user authorization.

### VI. Provisioned Device Compatibility

Firmware MUST preserve compatibility with already-provisioned devices: stored
configuration, device identity and field protocol contracts. Breaking changes REQUIRE
explicit migration documented in `spec.md`, `plan.md` and `tasks.md`, with rollback
strategy and field validation plan.

**v1 note:** no persistent storage or provisioning exists yet; this principle applies
when NVS or equivalent storage is introduced.

## Product Behavior — "Ligou, Tocou"

The dp-piezo firmware is **autonomous**: it MUST begin piezo oscillation immediately after
power is applied, without user interaction or runtime communication.

### Execution Model

1. **Safe initialization (boot):** configure clocks, GPIOs and peripherals with actuator
   outputs in a safe (inactive) state.
2. **Super-loop:** continuous piezo oscillation. No communication ISRs are required in v1.

### Safe Boot Sequence (MUST follow this order)

1. Configure `PWM.CH1P` and `PWM.CH1N` as **Analog** or **Pull-Down** so outputs start at
   0 V before timer activation.
2. Configure STM32G030 internal clocks for **64 MHz** system clock.
3. Configure and load TIM1 parameters (frequency, dead-time, complementary PWM) but keep
   the timer **disabled**.
4. Execute **soft-start** duty ramp (see Piezo Drive Contract).
5. Enter the infinite super-loop maintaining steady-state oscillation.

Skipping or reordering steps that leave H-bridge outputs active before configuration
MUST NOT ship in production firmware.

### Physical Alignment Requirement

The compile-time resonance frequency MUST match the physical transducer soldered to the
board. Frequency mismatch causes weak or absent vibration. There is no runtime tuning
interface in v1; changing the transducer model REQUIRES a firmware constant update and
re-validation.

## Piezo Drive Contract (TIM1)

TIM1 generates complementary square waves for the **RZ7899-MS** H-bridge.

| Parameter | Requirement |
|-----------|-------------|
| Mode | Complementary PWM (`TIM_CHANNEL_1` + `TIM_CHANNEL_1N`) |
| Frequency | **40 kHz** fixed; `ARR` pre-calculated at init for exact target |
| Steady-state duty | **50%** (`CCR1 = ARR / 2`) for maximum differential amplitude |
| Dead-time | **MUST** configure `BDTR` dead-time in **200–500 ns** range to prevent shoot-through |
| Soft-start | **MUST** ramp duty before steady state (e.g. 5% → 10% → 25% → 50%) in sub-millisecond steps to limit mechanical shock and inrush current |
| Timer enable | TIM1 MUST remain off until GPIO safe state and parameter load complete; enable only during soft-start ramp |

Rationale: complementary 50% PWM maximizes differential drive across the piezo; dead-time
prevents both H-bridge sides conducting during polarity inversion; soft-start protects
the crystal and supply from power-on transients.

## Project Constraints

This repository is **stm32-dp-piezo**, firmware for the dp-piezo product on STM32G030,
derived from the diponto ESP32 firmware template (Spec Kit workflow only).

| Constraint | Value |
|------------|-------|
| MCU | **STM32G030F6Px** (Cortex-M0+) |
| SDK | STM32CubeG0 / HAL + `arm-none-eabi-gcc` |
| ESP-IDF | Not used (template legacy) |
| Hardware | `hw-dp-piezo/04. Projeto/ST` |
| Product mode | Autonomous **"Ligou, Tocou"** |
| Execution model | Safe boot → super-loop |
| Piezo driver | TIM1 complementary PWM → **RZ7899-MS** |
| Resonance | **40 kHz** (`PIEZO_RESONANCE_HZ = 40000`) |
| Comms (v1) | None (no UART) |
| Firmware state | Behavior specified; implementation pending |
| Build gate (current) | `cmake -B build -S . && cmake --build build` (host stub) |
| Flash policy | No flash/erase without explicit user authorization |

Secrets, credentials, private keys and production tokens MUST NEVER be committed to the
repository or feature specs.

Items deferred to feature specs, CubeMX export and plans:

- STM32CubeMX project export and exact HAL/CMSIS versions
- Linker script from Cube export
- Exact pin map (`PWM.CH1P`, `PWM.CH1N`) from KiCad to firmware symbols
- Exact dead-time value in nanoseconds (within 200–500 ns) and HAL register encoding
- Soft-start step timing (milliseconds per duty step)
- Power modes and watchdog policy
- UART or other communication (out of scope v1)

## Cross-Platform Development

The template supports Windows, Linux and macOS development. Spec Kit scripts are versioned
in both `.specify/scripts/bash/` and `.specify/scripts/powershell/`.

- Use Bash scripts on Linux, macOS, WSL or Git Bash.
- Use PowerShell scripts on native Windows.
- Keep generated feature specs and tasks portable: avoid OS-specific paths unless the
  feature explicitly targets that OS.

## Governance

This constitution supersedes informal project habits and applies to this project until
explicitly amended. Amendments REQUIRE a documented reason, affected compatibility
contracts, migration impact and validation plan. `AGENTS.md` may add operational guidance,
but it MUST NOT weaken these principles.

**Version**: 1.1.0 | **Ratified**: 2026-07-06 | **Last Amended**: 2026-07-06
