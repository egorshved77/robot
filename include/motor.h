#ifndef MOTOR_H
#define MOTOR_H

#include "pico/stdlib.h"

void motor_init_pins();
void set_motor(uint in1, uint in2, uint pwm_pin, int speed);
void drive(int left_speed, int right_speed);

#endif // MOTOR_H
