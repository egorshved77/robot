#include "ultrasonic.h"
#include "config.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"

void ultrasonic_init() {
    uint pins_out[] = {TRIG_PIN, TRIG_PIN_LEFT, TRIG_PIN_RIGHT};
    for(int i=0; i<3; i++) { gpio_init(pins_out[i]); gpio_set_dir(pins_out[i], GPIO_OUT); }
    uint pins_in[] = {ECHO_PIN, ECHO_PIN_LEFT, ECHO_PIN_RIGHT};
    for(int i=0; i<3; i++) { gpio_init(pins_in[i]); gpio_set_dir(pins_in[i], GPIO_IN); }
}

float get_distance(uint trig_pin, uint echo_pin) {
    gpio_put(trig_pin, 0); sleep_us(2);
    gpio_put(trig_pin, 1); sleep_us(10);
    gpio_put(trig_pin, 0);
    absolute_time_t timeout = make_timeout_time_ms(30);
    while (gpio_get(echo_pin) == 0) if (absolute_time_diff_us(get_absolute_time(), timeout) <= 0) return 0.0;
    absolute_time_t start = get_absolute_time();
    while (gpio_get(echo_pin) == 1) if (absolute_time_diff_us(start, get_absolute_time()) > 30000) break; 
    return (float)absolute_time_diff_us(start, get_absolute_time()) / 58.0f;
}
