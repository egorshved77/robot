#include "motor.h"
#include "config.h"
#include "hardware/pwm.h"
#include "hardware/gpio.h"
#include <stdlib.h>

static void motor_init_pin(uint pin) {
    gpio_set_function(pin, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(pin);
    pwm_set_clkdiv(slice_num, 100.0f); 
    pwm_set_wrap(slice_num, PWM_WRAP);
    pwm_set_enabled(slice_num, true);
}

void motor_init_pins() {
    uint pins_out[] = {L_IN1, L_IN2, R_IN1, R_IN2};
    for(int i=0; i<4; i++) { 
        gpio_init(pins_out[i]); 
        gpio_set_dir(pins_out[i], GPIO_OUT); 
    }
    motor_init_pin(L_PWM); 
    motor_init_pin(R_PWM);
}

void set_motor(uint in1, uint in2, uint pwm_pin, int speed) {
    uint slice_num = pwm_gpio_to_slice_num(pwm_pin);
    uint channel = pwm_gpio_to_channel(pwm_pin);
    uint16_t duty = (uint16_t)(abs(speed) * PWM_WRAP / 100);
    if (speed > 0) { gpio_put(in1, 1); gpio_put(in2, 0); }
    else if (speed < 0) { gpio_put(in1, 0); gpio_put(in2, 1); }
    else { gpio_put(in1, 0); gpio_put(in2, 0); }
    pwm_set_chan_level(slice_num, channel, duty);
}

void drive(int left_speed, int right_speed) {
    set_motor(L_IN1, L_IN2, L_PWM, left_speed);
    set_motor(R_IN1, R_IN2, R_PWM, right_speed);
}
