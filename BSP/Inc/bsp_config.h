#ifndef BSP_CONFIG_H_
#define BSP_CONFIG_H_

#include "main.h"

/* ---------- LED ---------- */
#define LED1_GPIO_PORT      GPIOB
#define LED1_PIN            GPIO_PIN_0
#define LED2_GPIO_PORT      GPIOB
#define LED2_PIN            GPIO_PIN_1
#define LED3_GPIO_PORT      GPIOB
#define LED3_PIN            GPIO_PIN_2
#define LED4_GPIO_PORT      GPIOC           
#define LED4_PIN            GPIO_PIN_13

/* ---------- Buzzer ---------- */
#define BUZZER_GPIO_PORT    GPIOB
#define BUZZER_PIN          GPIO_PIN_10

/* ---------- KEY1 ---------- */
#define KEY1_GPIO_PORT      GPIOA
#define KEY1_PIN            GPIO_PIN_3

/* ---------- Servo PWM ---------- */
#define SERVO_TIM           htim4           // PSC=71, ARR=19999
#define SERVO_PAN_CHANNEL   TIM_CHANNEL_1   // PB6
#define SERVO_TILT_CHANNEL  TIM_CHANNEL_2   // PB7

#endif // BSP_CONFIG_H_
