# Data Model: Driver Piezo Autónomo ("Ligou, Tocou")

**Feature**: `specs/001-piezo-autonomous-driver/spec.md`  
**Plan**: `specs/001-piezo-autonomous-driver/plan.md`

---

## Entities

### `piezo_device_state_t`

Representa o estado lógico do dispositivo em relação ao driver piezo.

- `PIEZO_STATE_POWER_OFF` – alimentação ausente (estado teórico de partida)
- `PIEZO_STATE_SAFE_INIT` – GPIO/clock inicializados em condição segura (saídas em 0 V)
- `PIEZO_STATE_TIM_CONFIGURED` – TIM1 configurado (ARR/CCR/BDTR), porém desabilitado
- `PIEZO_STATE_SOFT_START` – rampa de duty em execução
- `PIEZO_STATE_STEADY_RUN` – regime permanente em 40 kHz, 50 % duty

### `piezo_config_t`

Configuração estática do driver para a revisão atual de hardware/firmware.

- `uint32_t resonance_hz` – frequência nominal de ressonância (40000)
- `uint32_t sysclk_hz` – clock de sistema (64000000)
- `uint16_t tim1_psc` – prescaler do TIM1 (0)
- `uint16_t tim1_arr` – auto-reload do TIM1 (1599)
- `uint16_t tim1_ccr_full` – valor de CCR1 correspondente a 50 % duty (800)
- `uint16_t dead_time_ns` – dead-time nominal em ns (300)
- `uint8_t soft_start_duty_pct[4]` – {5, 10, 25, 50}
- `uint16_t soft_start_step_ms` – duração de cada degrau da rampa (1 ms)

### `piezo_driver_t`

Handle opaco do driver, encapsulando estado interno e referência ao timer STM32.

- `piezo_config_t cfg` – cópia da configuração estática
- `piezo_device_state_t state` – estado corrente
- ponteiro/handle interno para instância de TIM1 (tipo específico HAL/CMSIS escondido no `.c`)

---

## State Transitions

| From                       | Event                     | To                         |
|----------------------------|---------------------------|----------------------------|
| POWER_OFF                  | Alimentação aplicada      | SAFE_INIT                  |
| SAFE_INIT                  | GPIO+clock OK             | TIM_CONFIGURED             |
| TIM_CONFIGURED             | Início da soft-start      | SOFT_START                 |
| SOFT_START                 | Rampa concluída           | STEADY_RUN                 |
| STEADY_RUN                 | Alimentação mantida       | STEADY_RUN                 |

Eventos de erro (por exemplo, falha de inicialização HAL) são tratados com retorno `PIEZO_ERR_*`
para o chamador, sem estado adicional na máquina simples acima.

---

## Validation Rules

- `resonance_hz` MUST ser igual a 40000 para esta revisão de produto.
- `dead_time_ns` MUST estar entre 200 e 500 (ns) conforme constituição.
- `soft_start_duty_pct` último elemento MUST ser igual a 50 (porcento de duty nominal).
- `sysclk_hz`, `tim1_psc` e `tim1_arr` MUST satisfazer:

  \\\\(sysclk\_hz / (tim1\_psc + 1) / (tim1\_arr + 1) = resonance\_hz\\\\)

- `tim1_ccr_full` MUST ser aproximadamente (tim1_arr + 1) / 2 (dentro de 1 tick de tolerância).

