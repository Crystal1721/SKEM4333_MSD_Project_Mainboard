#ifndef BSP_PWM_H_
#define BSP_PWM_H_

#include <stdint.h>

typedef enum { 
    PWM_PAN = 0, 
    PWM_TILT 
} pwm_ch_t;

void bsp_pwm_init(void);
void bsp_pwm_set_us(pwm_ch_t ch, uint16_t us);

#endif // BSP_PWM_H_