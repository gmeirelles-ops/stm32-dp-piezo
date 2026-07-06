# Piezo Driver API Contract

**Feature**: `specs/001-piezo-autonomous-driver/spec.md`

API pública em C entre `main` (ou camada de aplicação) e o driver de piezo. Esta interface
não deve expor tipos HAL específicos; handles HAL ficam encapsulados em `piezo_driver.c`.

```c
typedef enum {
    PIEZO_OK = 0,
    PIEZO_ERR_INVALID_ARG,
    PIEZO_ERR_HAL
} piezo_result_t;

piezo_result_t piezo_driver_init(void);
/* Configura GPIO em estado seguro, inicializa clock/timer e carrega ARR/CCR/BDTR
 * sem habilitar a saída de PWM. Após retorno PIEZO_OK, o hardware está pronto
 * para a rampa de soft-start.
 */

piezo_result_t piezo_soft_start(void);
/* Executa a rampa de duty (5 → 10 → 25 → 50 %) com delays em ms definidos pela
 * configuração. Habilita TIM1 apenas durante a rampa e termina em regime de 50 %.
 */

piezo_result_t piezo_run_steady(void);
/* Garante que TIM1 está em regime permanente (40 kHz, 50 % duty). Pode ser usada
 * após soft-start para reenforçar o estado de STEADY_RUN.
 */

void piezo_super_loop(void);
/* Loop infinito; pode opcionalmente chamar __WFI() ou manter um idle simples,
 * mantendo o TIM1 a correr enquanto a alimentação estiver presente.
 */
```

