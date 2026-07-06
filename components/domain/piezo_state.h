#ifndef PIEZO_STATE_H
#define PIEZO_STATE_H

typedef enum {
    PIEZO_STATE_POWER_OFF = 0,
    PIEZO_STATE_SAFE_INIT,
    PIEZO_STATE_TIM_CONFIGURED,
    PIEZO_STATE_SOFT_START,
    PIEZO_STATE_STEADY_RUN
} piezo_device_state_t;

piezo_device_state_t piezo_state_get(void);
void piezo_state_set(piezo_device_state_t state);
int piezo_state_transition(piezo_device_state_t expected, piezo_device_state_t next);

#endif /* PIEZO_STATE_H */
