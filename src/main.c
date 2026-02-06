#include <stdio.h>
#include "pico/stdlib.h"
#include "config.h"
#include "motor.h"
#include "ir_sensor.h"
#include "ultrasonic.h"

volatile bool auto_mode = false;
absolute_time_t stop_timer; 
uint32_t last_valid_cmd = 0;

// INTELIGENTNA PAUZA (Słucha pilota podczas jazdy auto)
bool smart_sleep(int ms) {
    for(int i=0; i < ms/10; i++) {
        if (gpio_get(IR_PIN) == 0) {
            uint32_t cmd = decode_ir();
            if (cmd == CMD_MODE_SWITCH) { 
                auto_mode = false; drive(0,0); return true; 
            }
        }
        sleep_ms(10);
    }
    return false;
}

int main() {
    stdio_init_all();
    
    // LED Init
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    // Modules Init
    motor_init_pins();
    ir_sensor_init();
    ultrasonic_init();

    stop_timer = get_absolute_time();

    while (true) {
        // CZYTAJ PILOTA 
        if (gpio_get(IR_PIN) == 0) {
            uint32_t cmd = decode_ir();
            if (cmd != 0) {
                if (cmd == NEC_REPEAT_CODE) cmd = last_valid_cmd;
                else last_valid_cmd = cmd;

                if (cmd == CMD_MODE_SWITCH) {
                    drive(0,0); auto_mode = !auto_mode;
                    gpio_put(LED_PIN, auto_mode); sleep_ms(400); 
                } 
                else if (!auto_mode) {
                    if (cmd == CMD_PRZOD) drive(65, 65);
                    else if (cmd == CMD_TYL) drive(-65, -65);
                    else if (cmd == CMD_LEWO) drive(-55, 55);
                    else if (cmd == CMD_PRAWO) drive(55, -55);
                    stop_timer = make_timeout_time_ms(250);
                }
            }
        }

        if (!auto_mode) {
            if (absolute_time_diff_us(get_absolute_time(), stop_timer) < 0) drive(0,0);
        } 
        else {
            // --- TRYB AUTO 
            float dist = get_distance(TRIG_PIN, ECHO_PIN);
            float dL = get_distance(TRIG_PIN_LEFT, ECHO_PIN_LEFT);
            float dR = get_distance(TRIG_PIN_RIGHT, ECHO_PIN_RIGHT);

            if (dist > 0.1 && dist < 30.0) { // Przeszkoda przód
                drive(0,0); if(smart_sleep(100)) continue;
                drive(-40,-40); if(smart_sleep(300)) continue;
                if (dR > dL) drive(50,-50); else drive(-50,50);
                if(smart_sleep(350)) continue;
            } else if (dL > 0.1 && dL < 20.0) {
                drive(45, 25); // Omijaj lewą
            } else if (dR > 0.1 && dR < 20.0) {
                drive(25, 45); // Omijaj prawą
            } else {
                drive(35, 35); // Jedź prosto
            }
            sleep_ms(20);
        }
    }
}
