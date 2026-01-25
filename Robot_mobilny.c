#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"

// SILNIK Lewy
#define L_IN1 12
#define L_IN2 13
#define L_PWM 15

// SILNIK Prawy
#define R_IN1 10
#define R_IN2 11
#define R_PWM 14

//Czujnik IR
#define IR_PIN 16
#define LED_PIN 25

// CZUJNIK ŚRODKOWY
#define TRIG_PIN 4
#define ECHO_PIN 5

//CZUJNIK LEWY
#define TRIG_PIN_LEFT 2
#define ECHO_PIN_LEFT 3

//CZUJNIK PRAWY
#define TRIG_PIN_RIGHT 6
#define ECHO_PIN_RIGHT 7

#define PWM_WRAP 12500 

//KODY PILOTA
#define CMD_PRZOD 0xe718ff00
#define CMD_TYL 0xad52ff00
#define CMD_LEWO 0xf708ff00
#define CMD_PRAWO 0xa55aff00
#define CMD_MODE_SWITCH 0xe31cff00
#define NEC_REPEAT_CODE 0xFFFFFFFF

volatile bool auto_mode = false;
absolute_time_t stop_timer;
__uint32_t last_valid_cmd = 0;

void motor_init_pin(uint pin) {
    gpio_set_function(pin, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(pin);
    // Dzielnik zegara - zapobiega piszczeniu silników
    pwm_set_clkdiv(slice_num, 100.0f); 
    pwm_set_wrap(slice_num, PWM_WRAP);
    pwm_set_enabled(slice_num, true);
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

uint32_t decode_ir(){
    if(gpio_get(IR_PIN) == 1) return 0;
    absolute_time_t t1 = get_absolute_time();
    while(gpio_get(IR_PIN) == 0); if(absolute_time_diff_us(t1, get_absolute_time()) > 10000) return 0;
    int32_t start_low = absolute_time_diff_us(t1, get_absolute_time());
    if(start_low < 7000) return 0;
    t1 = get_absolute_time();
    while(gpio_get(IR_PIN) == 1); if(absolute_time_diff_us(t1, get_absolute_time()) > 6000) return 0;
    int32_t start_high = absolute_time_diff_us(t1, get_absolute_time());
    if(start_high > 1500 && start_high < 3500) return NEC_REPEAT_CODE;
    if(start_high < 3500)return 0;
    uint32_t code = 0;
    for(int i=0; i<32; i++){
        t1 = get_absolute_time();
        while(gpio_get(IR_PIN) == 0); if(absolute_time_diff_us(t1, get_absolute_time()) > 1000) return 0;
        t1 = get_absolute_time();
        while(gpio_get(IR_PIN) == 1); if(absolute_time_diff_us(t1, get_absolute_time()) > 2500) return 0;
        if(absolute_time_diff_us(t1, get_absolute_time()) > 1000) code|= (1 << i);
    }
    return code;
}
//funkcja pomiary ofległosci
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
    sleep_ms(2000); // Czas na start USB

    // Inicjalizacja pinów
    uint pins_out[] = {LED_PIN, L_IN1, L_IN2, R_IN1, R_IN2, TRIG_PIN, TRIG_PIN_LEFT, TRIG_PIN_RIGHT};
    for(int i = 0; i<8; i++){gpio_init(pins_out[i]); gpio_set_dir(pins_out[i], GPIO_OUT);}

    uint pins_in[] = {ECHO_PIN, ECHO_PIN_LEFT, ECHO_PIN_RIGHT, IR_PIN};
    for(int i = 0; i<4; i++){gpio_init(pins_in[i]); gpio_set_dir(pins_in[i], GPIO_IN);}

    gpio_pull_up(IR_PIN);

    // Inicjalizacja PWM dla silników
    motor_init_pin(L_PWM);
    motor_init_pin(R_PWM);
    stop_timer = get_absolute_time();


    printf("Robot gotowy (Wersja finalna)\n");

    // Mrugnij na start
    for(int i=0; i<3; i++) {
        gpio_put(LED_PIN, 1); sleep_ms(200);
        gpio_put(LED_PIN, 0); sleep_ms(200);
    }

    while (true) {
        // ODCZYT PILOTA IR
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
        if(!auto_mode){
            if(absolute_time_diff_us(get_absolute_time(), stop_timer) < 0) drive(0,0);
        }
        else {
            // TRYB AUTONOMICZNY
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