#include "bsp_pwm.h"

#include "tim.h"

#include "bsp_config.h"

#define PWM_MIN_US     500
#define PWM_MAX_US     2500
#define PWM_CENTER_US  1500

static const uint32_t pwm_channel[] = { 
    SERVO_PAN_CHANNEL, 
    SERVO_TILT_CHANNEL 
};

void bsp_pwm_init(void)
{
    bsp_pwm_set_us(PWM_PAN,  PWM_CENTER_US);    
    bsp_pwm_set_us(PWM_TILT, PWM_CENTER_US);

    if (HAL_TIM_PWM_Start(&SERVO_TIM, SERVO_PAN_CHANNEL) != HAL_OK) Error_Handler();
    if (HAL_TIM_PWM_Start(&SERVO_TIM, SERVO_TILT_CHANNEL) != HAL_OK) Error_Handler();
}

void bsp_pwm_set_us(pwm_ch_t ch, uint16_t us)
{
    if (us < PWM_MIN_US) us = PWM_MIN_US;
    if (us > PWM_MAX_US) us = PWM_MAX_US;

    __HAL_TIM_SET_COMPARE(&SERVO_TIM, pwm_channel[ch], us);
}