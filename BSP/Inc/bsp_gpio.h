#ifndef BSP_GPIO_H_
#define BSP_GPIO_H_

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    LED_1 = 0,
    LED_2,
    LED_3
} led_t;

void bsp_gpio_init(void);
void bsp_led_set(led_t led, bool on);
void bsp_buzzer_set(bool on);
void bsp_heartbeat_toggle(void);
bool bsp_key1_is_down(void);
bool bsp_key1_wait_press(uint32_t timeout_ms);

#endif // BSP_GPIO_H_