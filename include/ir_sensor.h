#ifndef IR_SENSOR_H
#define IR_SENSOR_H

#include "pico/stdlib.h"

void ir_sensor_init();
uint32_t decode_ir();

#endif // IR_SENSOR_H
