#ifndef CONFIG_H
#define CONFIG_H

// --- PINY ---
#define L_IN1 12
#define L_IN2 13
#define L_PWM 15 

#define R_IN1 10
#define R_IN2 11
#define R_PWM 14

#define IR_PIN 16
#define LED_PIN 25

#define TRIG_PIN 4        
#define ECHO_PIN 5
#define TRIG_PIN_LEFT 2   
#define ECHO_PIN_LEFT 3
#define TRIG_PIN_RIGHT 6  
#define ECHO_PIN_RIGHT 7

#define PWM_WRAP 12500 

// KODY PILOTA
#define CMD_PRZOD       0xe718ff00
#define CMD_TYL         0xad52ff00
#define CMD_LEWO        0xf708ff00
#define CMD_PRAWO       0xa55aff00
#define CMD_MODE_SWITCH 0xe31cff00 
#define NEC_REPEAT_CODE 0xFFFFFFFF

#endif // CONFIG_H
