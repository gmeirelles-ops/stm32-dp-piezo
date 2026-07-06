#ifndef PIEZO_CONFIG_H
#define PIEZO_CONFIG_H

#include <stdint.h>

/*
 * POC bancada (ESP32 MCPWM): sweep contínuo estilo Intelbras 2500–3900 Hz.
 * Placa final ST: TIM1 complementar via RZ7899-MS @ +24 V (sem queda BJT do L298N).
 */
#define PIEZO_MODE_ALARM          1

#define PIEZO_SYSCLK_HZ           64000000U

#if PIEZO_MODE_ALARM
#define PIEZO_SWEEP_HZ_MIN        2500U
#define PIEZO_SWEEP_HZ_MAX        3900U
#define PIEZO_SWEEP_STEP_HZ       5U
#define PIEZO_SWEEP_STEP_MS       2U

#define PIEZO_RESONANCE_HZ        3000U
#define PIEZO_TIM1_PSC            0U
#define PIEZO_TIM1_ARR            21333U   /* 64 MHz / 3000 − 1 (centro do sweep) */
#define PIEZO_TIM1_CCR_FULL       10667U
#define PIEZO_ALARM_DUTY_PCT      85U
#else
#define PIEZO_RESONANCE_HZ        40000U
#define PIEZO_TIM1_PSC            0U
#define PIEZO_TIM1_ARR            1599U
#define PIEZO_TIM1_CCR_FULL       800U
#endif

#define PIEZO_DEAD_TIME_NS        300U

#define PIEZO_SOFT_START_STEP_MS  1U
#define PIEZO_SOFT_START_STEP_COUNT 4U

static const uint8_t PIEZO_SOFT_START_DUTY_PCT[PIEZO_SOFT_START_STEP_COUNT] = {
    5U, 10U, 25U, 50U
};

#endif /* PIEZO_CONFIG_H */
