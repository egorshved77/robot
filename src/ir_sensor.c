#include "ir_sensor.h"
#include "config.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"

void ir_sensor_init() {
    gpio_init(IR_PIN);
    gpio_set_dir(IR_PIN, GPIO_IN);
    gpio_pull_up(IR_PIN);
}

uint32_t decode_ir() {
    if (gpio_get(IR_PIN) == 1) return 0; 
    absolute_time_t t1 = get_absolute_time();
    while(gpio_get(IR_PIN) == 0) if(absolute_time_diff_us(t1, get_absolute_time()) > 10000) return 0;
    int32_t start_low = absolute_time_diff_us(t1, get_absolute_time());
    if (start_low < 7000) return 0; 
    t1 = get_absolute_time();
    while(gpio_get(IR_PIN) == 1) if(absolute_time_diff_us(t1, get_absolute_time()) > 6000) return 0;
    int32_t start_high = absolute_time_diff_us(t1, get_absolute_time());
    if (start_high > 1500 && start_high < 3500) return NEC_REPEAT_CODE;
    if (start_high < 3500) return 0; 
    uint32_t code = 0;
    for (int i = 0; i < 32; i++) {
        t1 = get_absolute_time();
        while(gpio_get(IR_PIN) == 0) if(absolute_time_diff_us(t1, get_absolute_time()) > 1000) return 0;
        t1 = get_absolute_time();
        while(gpio_get(IR_PIN) == 1) if(absolute_time_diff_us(t1, get_absolute_time()) > 2500) return 0;
        if (absolute_time_diff_us(t1, get_absolute_time()) > 1000) code |= (1 << i);
    }
    return code;
}
