# Hardware Timing Contract — Driver Piezo Autónomo

**Feature**: `specs/001-piezo-autonomous-driver/spec.md`  
**Plan**: `specs/001-piezo-autonomous-driver/plan.md`

Fonte única para constantes de temporização e pinagem do driver piezo. Implementação e testes
devem referenciar estes valores.

```text
MCU                 = STM32G030F6Px
BOARD               = hw-dp-piezo/04. Projeto/ST (variante ST)

PIEZO_RESONANCE_HZ  = 40000
SYSCLK_HZ           = 64000000

TIM1_PSC            = 0
TIM1_ARR            = 1599          # f = 64e6 / (PSC+1) / (ARR+1) = 40 kHz
TIM1_CCR_FULL       = 800           # ~50 % duty

DEAD_TIME_NS        = 300           # dentro da faixa 200–500 ns (constituição v1.1.0)

SOFT_START_DUTY_PCT = {5, 10, 25, 50}
SOFT_START_STEP_MS  = 1

PWM_CH1P_PIN        = PA8           # TIM1_CH1
PWM_CH1N_PIN        = PA7           # TIM1_CH1N
```

