#ifndef MODULES_DEVICE_SERVO_H_
#define MODULES_DEVICE_SERVO_H_

#include <stdbool.h>

#include "bsp_pwm.h"

typedef struct {
    pwm_ch_t ch;
    float center_us;        
    float us_per_deg;       
    float min_deg;
    float max_deg;
    bool  reverse;          
    float angle;            
} servo_t;

void servo_set_angle(servo_t *s, float deg);
void servo_move(servo_t *s, float delta_deg);


#endif // MODULES_DEVICE_SERVO_H_