#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include "pico/stdlib.h"

void ultrasonic_init();
float get_distance(uint trig_pin, uint echo_pin);

#endif // ULTRASONIC_H
