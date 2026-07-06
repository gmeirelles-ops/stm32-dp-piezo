#include "piezo_state.h"

static piezo_device_state_t s_state = PIEZO_STATE_POWER_OFF;

piezo_device_state_t piezo_state_get(void)
{
    return s_state;
}

void piezo_state_set(piezo_device_state_t state)
{
    s_state = state;
}

int piezo_state_transition(piezo_device_state_t expected, piezo_device_state_t next)
{
    if (s_state != expected) {
        return -1;
    }
    s_state = next;
    return 0;
}
