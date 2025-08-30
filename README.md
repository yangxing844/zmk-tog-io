simple behavior that toggles io on falling and rising edge of the keyswitch press
add this to your config:
```c
CONFIG_PWM=y
CONFIG_LED_PWM=y

add this to your keyboard's board.keymap file:

```c 
#include <behaviors/toggle_io.dtsi> // for toggle behavior
#include <behaviors/on_io.dtsi> // for on behavior
#include <behaviors/off_io.dtsi> // for off behavior
/ {
    keymap {
        ...
        some_layer {
            bindings = <
                ...
                &tog_io 0 // LED0
                &on_io 1  // LED1
                &off_io 2 // LED2
                ...
            >;
        };
    };
};

&pinctrl {
	pwm0_default_led: pwm0_default_led {
		group1 {
			psels = <NRF_PSEL(PWM_OUT0, 0, 15)>, //LED0
							<NRF_PSEL(PWM_OUT1, 0, 22)>, // LED 1
							<NRF_PSEL(PWM_OUT1, 0, 23)>, // LED 2
							<NRF_PSEL(PWM_OUT1, 0, 25)>, // LED 3
							<NRF_PSEL(PWM_OUT2, 0, 24)>; // LED 4
		};
	};
	pwm0_sleep_led: pwm0_sleep_led {
		group1 {
			psels = <NRF_PSEL(PWM_OUT0, 0, 15)>, // LED0
							<NRF_PSEL(PWM_OUT1, 0, 22)>, // LED 1
							<NRF_PSEL(PWM_OUT1, 0, 23)>, // LED 2
							<NRF_PSEL(PWM_OUT1, 0, 25)>, // LED 3
                    <NRF_PSEL(PWM_OUT2, 0, 24)>; // LED 4
			low-power-enable;
		};
	};
};
&pwm0 {
	status = "okay";
	pinctrl-0 = <&pwm0_default_led>;
	pinctrl-1 = <&pwm0_sleep_led>;
	pinctrl-names = "default", "sleep";
};
/ {
pwmleds {
		compatible = "pwm-leds";
		pwm_led0: led_0 {
			pwms = <&pwm0 0 0 PWM_POLARITY_INVERTED>;
		};
		pwm_led1: led_1 {
			pwms = <&pwm0 1 0 PWM_POLARITY_INVERTED>;
		};
		pwm_led2: led_2 {
			pwms = <&pwm0 2 0 PWM_POLARITY_INVERTED>;
		};
		pwm_led3: led_3 {
			pwms = <&pwm0 3 0 PWM_POLARITY_INVERTED>;
		};
		pwm_led4: led_4 {
			pwms = <&pwm0 4 0 PWM_POLARITY_INVERTED>;
		};
	};
	aliases {
		pwm-led0 = &pwm_led0;
		pwm-led1 = &pwm_led1;
		pwm-led2= &pwm_led2;
		pwm-led3 = &pwm_led3;
		pwm-led4 = &pwm_led4;
	};
};

