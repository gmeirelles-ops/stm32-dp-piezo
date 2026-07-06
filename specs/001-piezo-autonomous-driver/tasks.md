---
description: "Task list for Driver Piezo Autónomo (Ligou, Tocou)"
---

# Tasks: Driver Piezo Autónomo ("Ligou, Tocou")

**Input**: Design documents from `specs/001-piezo-autonomous-driver/`

**Prerequisites**: plan.md, spec.md, research.md, data-model.md, contracts/, quickstart.md

**Tests**: Not requested in spec — validation is hardware-based per quickstart.md (SC-001–SC-004).

**Organization**: Tasks grouped by user story for independent implementation and testing.

## Format: `[ID] [P?] [Story] Description`

- **[P]**: Can run in parallel (different files, no dependencies)
- **[Story]**: User story label (US1, US2, US3)
- Include exact file paths in descriptions

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: Create component layout and build wiring for piezo driver feature.

- [x] T001 Create directory tree `components/domain/`, `components/drivers/piezo/`, `components/platform/stm32g0/` per plan.md
- [x] T002 Update `components/CMakeLists.txt` to add subdirectories and link piezo/platform/domain libraries to `main`
- [x] T003 [P] Add `components/drivers/piezo/piezo_config.h` with constants from `specs/001-piezo-autonomous-driver/contracts/hardware-timing.md` (40 kHz, ARR=1599, CCR=800, dead-time 300 ns, soft-start steps)
- [x] T004 [P] Add `components/platform/stm32g0/board.h` mapping `PWM_CH1P_PIN` PA8 and `PWM_CH1N_PIN` PA7 per hardware ST KiCad

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: Platform primitives and domain state required before any user story.

**⚠️ CRITICAL**: No user story work can begin until this phase is complete.

- [x] T005 Implement `components/platform/stm32g0/gpio_safe.c` and header — configure PA7/PA8 as GPIO output LOW with pull-down before AF (safe boot step 1)
- [x] T006 Implement `components/platform/stm32g0/clock.c` and header — 64 MHz SYSCLK via HSI+PLL (or delegate to CubeMX `SystemClock_Config` when export exists)
- [x] T007 Implement `components/platform/stm32g0/delay.c` and header — millisecond delay for soft-start (SysTick-based when HAL available)
- [x] T008 [P] Implement `components/domain/piezo_state.h` and `piezo_state.c` with `piezo_device_state_t` enum and transitions per `data-model.md`
- [ ] T009 Generate STM32CubeMX project for STM32G030F6Px (64 MHz, TIM1 CH1/CH1N, PA8/PA7, dead-time ~300 ns) and export to `sdk/stm32-dp-piezo/` per `quickstart.md` §3 — **blocked: requires STM32CubeMX GUI**
- [x] T010 Update root `CMakeLists.txt` to integrate `sdk/stm32-dp-piezo/` when `STM32_CUBE_PATH` is set (replace current FATAL_ERROR stub path)

**Checkpoint**: Platform layer ready; CubeMX export present or documented as blocker for device binary.

---

## Phase 3: User Story 1 — Operação imediata ao energizar (Priority: P1) 🎯 MVP

**Goal**: Piezo oscillates automatically at 40 kHz / 50% duty after power-on without user interaction.

**Independent Test**: Apply +24 V; verify continuous vibration/atomization within 500 ms (SC-001) with scope on PA8/PA7 showing ~40 kHz complementary PWM.

### Implementation for User Story 1

- [x] T011 [P] [US1] Create `components/drivers/piezo/piezo_driver.h` with public API from `contracts/piezo-driver-api.md` (`piezo_result_t`, `piezo_driver_init`, `piezo_run_steady`, `piezo_super_loop`)
- [x] T012 [US1] Implement `components/drivers/piezo/piezo_driver.c` — TIM1 complementary PWM init (PSC=0, ARR=1599, CCR1=800, BDTR dead-time), timer configured but disabled until soft-start (depends T003, T005–T007, T009)
- [x] T013 [US1] Implement `piezo_run_steady()` and `piezo_super_loop()` in `components/drivers/piezo/piezo_driver.c` — maintain 50% duty 40 kHz in infinite loop
- [x] T014 [US1] Update `main/main.c` — call `piezo_driver_init()` → `piezo_soft_start()` (stub OK until US2) → `piezo_run_steady()` → `piezo_super_loop()` for STM32 build; keep host stub path when `DP_PIEZO_PLATFORM_STUB`

**Checkpoint**: MVP firmware drives piezo at steady state after boot on hardware (requires T009 device build).

---

## Phase 4: User Story 2 — Partida segura sem dano (Priority: P2)

**Goal**: Soft-start ramp 5→10→25→50% duty before full power; no audible snap at power-on (SC-002).

**Independent Test**: 10 power cycles; no mechanical snap; supply current peak within acceptable limits.

### Implementation for User Story 2

- [x] T015 [US2] Implement `piezo_soft_start()` in `components/drivers/piezo/piezo_driver.c` — duty ramp {5,10,25,50}% with 1 ms per step, enable TIM1 only during ramp, end at 50%
- [x] T016 [US2] Enforce safe boot order in `main/main.c`: gpio_safe → clock → tim configure (off) → soft_start → super_loop per constitution v1.1.0
- [x] T017 [US2] Update `components/domain/piezo_state.c` transitions through SOFT_START to STEADY_RUN on successful ramp

**Checkpoint**: Power-on is smooth; soft-start MUST completes before steady 50% duty.

---

## Phase 5: User Story 3 — Validação de fabricação sem interface (Priority: P3)

**Goal**: Manufacturing can accept/reject units using physical tests only (no UART).

**Independent Test**: Run quickstart.md §5 checklist on sample units; incompatible transducer fails detectably (SC-004).

### Implementation for User Story 3

- [x] T018 [P] [US3] Add manufacturing acceptance section to `specs/001-piezo-autonomous-driver/quickstart.md` with pass/fail table mapping SC-001–SC-004 to concrete measurements
- [x] T019 [US3] Ensure `main/main.c` does not initialize UART (PA9/PA10) — confirm no `HAL_UART_Init` in platform or driver code (FR-009)

**Checkpoint**: Quickstart fully executable as factory test procedure.

---

## Phase 6: Polish & Cross-Cutting Concerns

**Purpose**: Build validation, docs, and hardware readiness.

- [ ] T020 [P] Run `cmake -B build -S . && cmake --build build` and fix any compile errors in stub configuration — **blocked: `cmake` not in PATH on this machine**
- [ ] T021 Run device build with `STM32_CUBE_PATH` after T009/T010; document result in feature notes — **blocked: CubeMX export pending (T009)**
- [x] T022 [P] Update `README.md` and `AGENTS.md` SPECKIT block — mark `/speckit.tasks` done; next step `/speckit.implement`
- [ ] T023 Execute hardware validation per `quickstart.md` §5 (requires user authorization for flash) and record SC-001–SC-004 results — **blocked: hardware + flash authorization**

---

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: No dependencies — start immediately
- **Foundational (Phase 2)**: Depends on Phase 1 — **BLOCKS** all user stories
- **US1 (Phase 3)**: Depends on Phase 2 — MVP target
- **US2 (Phase 4)**: Depends on Phase 3 (extends driver soft-start)
- **US3 (Phase 5)**: Depends on Phase 3 (validation docs); can parallelize T018 with US2
- **Polish (Phase 6)**: Depends on US1–US3 implementation tasks

### User Story Dependencies

- **US1 (P1)**: Requires Foundational — no dependency on US2/US3
- **US2 (P2)**: Requires US1 driver skeleton — adds soft-start on top
- **US3 (P3)**: Requires US1 behavior — documents factory validation

### Within Each User Story

- Headers/config before `.c` implementation
- Platform (gpio/clock/delay) before driver
- Driver before `main.c` orchestration
- CubeMX export (T009) before device build (T021)

### Parallel Opportunities

- T003, T004 in Setup can run in parallel
- T008 parallel with T005–T007 after T004
- T011 parallel with domain work once T003 exists
- T018 parallel with US2 implementation
- T020, T022 parallel in Polish phase

---

## Parallel Example: User Story 1

```bash
# After Phase 2 complete, launch in parallel:
Task T011: "Create piezo_driver.h in components/drivers/piezo/piezo_driver.h"
Task T008: "piezo_state.c already done in foundational"

# Then sequential:
Task T012 → T013 → T014
```

---

## Implementation Strategy

### MVP First (User Story 1 Only)

1. Complete Phase 1: Setup
2. Complete Phase 2: Foundational (including CubeMX export T009)
3. Complete Phase 3: US1 — steady-state oscillation
4. **STOP and VALIDATE** on hardware: 40 kHz, vibration within 500 ms

### Incremental Delivery

1. Setup + Foundational → platform ready
2. US1 → test steady oscillation (MVP)
3. US2 → add soft-start → retest power-on (SC-002)
4. US3 → finalize factory quickstart → production readiness

### Parallel Team Strategy

- Developer A: CubeMX + CMake (T009, T010)
- Developer B: Platform layer (T005–T007)
- Developer C: Driver API + US1 (T011–T014)
- Merge before hardware validation (T023)

---

## Notes

- Flash/erase on real hardware requires explicit user authorization (`AGENTS.md`)
- Host stub build validates tree only; SC-001–SC-004 require device binary + hardware
- All timing constants MUST come from `contracts/hardware-timing.md`
- Pin map MUST match `hw-dp-piezo/04. Projeto/ST` (PA8/PA7) — no changes without spec amendment
