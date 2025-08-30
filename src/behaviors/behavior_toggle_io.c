/*
 * Copyright (c) 2020 The ZMK Contributors
 *
 * SPDX-License-Identifier: MIT
 */

#define DT_DRV_COMPAT zmk_behavior_toggle_io

// Dependencies
#include <zephyr/device.h>
#include <drivers/behavior.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/pwm.h>

#include "get_gpio.h"
#include <zmk/behavior.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);
#define MIN_PERIOD PWM_SEC(1U) / 128U

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)


static int on_keymap_binding_pressed(struct zmk_behavior_binding *binding,
                                     struct zmk_behavior_binding_event event) {
		const struct pwm_dt_spec *pwm_led0 = get_gpio_device_by_number(binding->param1);
		uint32_t period;
		int ret;

		printk("PWM-based blinky\n");

		if (!pwm_is_ready_dt(pwm_led0)) {
			return 0;
		}

		period = 7812500;
		ret = pwm_set_dt(pwm_led0, period, 0);

		printk("periods %u",
					period);
		if (ret) {
			printk("Error %d: failed to set pulse width\n", ret);
			return 0;
		}
    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_keymap_binding_released(struct zmk_behavior_binding *binding,
                                      struct zmk_behavior_binding_event event) {
		const struct pwm_dt_spec *pwm_led0 = get_gpio_device_by_number(binding->param1);

		uint32_t period;
		int ret;

		printk("PWM-based blinky\n");

		if (!pwm_is_ready_dt(pwm_led0)) {
			return 0;
		}

			period = 7812500;
			ret = pwm_set_dt(pwm_led0, period, period);

			printk("periods %u",
					 period);
			if (ret) {
				printk("Error %d: failed to set pulse width\n", ret);
				return 0;
			}
    return ZMK_BEHAVIOR_OPAQUE;
}
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
// Set up the values for commands that take no additional parameter.

// Set up the "no arg" metadata set.
// Set up the possible param1 values for commands that take a profile index for param2
static const struct behavior_parameter_value_metadata prof_index_param1_values[] = {
    {
        .display_name = "PORT 0",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE,
				.value = 0,
		},
    {
        .display_name = "PORT 1",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE,
        .value = 1,
    },
};

// Set up the param2 value metadata for the valid range of possible profiles to pick from.
static const struct behavior_parameter_value_metadata prof_index_param2_values[] = {
    {
        .display_name = "pin",
        .type = BEHAVIOR_PARAMETER_VALUE_TYPE_RANGE,
        .range = {.min = 0, .max = 32},
    },
};

// Set up the metadata set for the commands that take a profile for the second parameter.
static const struct behavior_parameter_metadata_set profile_index_metadata_set = {
    .param1_values = prof_index_param1_values,
    .param1_values_len = ARRAY_SIZE(prof_index_param1_values),
    .param2_values = prof_index_param2_values,
    .param2_values_len = ARRAY_SIZE(prof_index_param2_values),
};

// Finally, expose all the sets in the top level aggregate structure.
static const struct behavior_parameter_metadata_set metadata_sets[] = {profile_index_metadata_set};

static const struct behavior_parameter_metadata metadata = {
    .sets_len = ARRAY_SIZE(metadata_sets),
    .sets = metadata_sets,
};

#endif // IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
static const struct behavior_driver_api behavior_toggle_io_driver_api = {
    .binding_pressed = on_keymap_binding_pressed,
    .binding_released = on_keymap_binding_released,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .parameter_metadata = &metadata,
#endif // IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
};
#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */

BEHAVIOR_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT,
                        &behavior_toggle_io_driver_api);
