#include <zephyr/device.h>
#include <drivers/behavior.h>

#include <zephyr/drivers/pwm.h>
#include <zmk/behavior.h>

static inline const struct pwm_dt_spec *get_gpio_device_by_number(int num) {
    static const struct pwm_dt_spec specs[] = {
        PWM_DT_SPEC_GET(DT_ALIAS(pwm_led0)),
        PWM_DT_SPEC_GET(DT_ALIAS(pwm_led1)),
        PWM_DT_SPEC_GET(DT_ALIAS(pwm_led2)),
    };

    if (num >= 0 && num < ARRAY_SIZE(specs)) {
        return &specs[num];
    }
    return NULL;
}