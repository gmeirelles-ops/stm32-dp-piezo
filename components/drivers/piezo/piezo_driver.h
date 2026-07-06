#ifndef PIEZO_DRIVER_H
#define PIEZO_DRIVER_H

typedef enum {
    PIEZO_OK = 0,
    PIEZO_ERR_INVALID_ARG,
    PIEZO_ERR_HAL
} piezo_result_t;

piezo_result_t piezo_driver_init(void);
piezo_result_t piezo_soft_start(void);
piezo_result_t piezo_run_steady(void);
void piezo_super_loop(void);

#endif /* PIEZO_DRIVER_H */
