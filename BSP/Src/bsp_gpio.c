#include "bsp_gpio.h"
#include "bsp_config.h"

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

static GPIO_TypeDef *const led_port[] = {
    LED1_GPIO_PORT, 
    LED2_GPIO_PORT, 
    LED3_GPIO_PORT 
};

static const uint16_t led_pin[] = { 
    LED1_PIN, 
    LED2_PIN, 
    LED3_PIN 
};

static SemaphoreHandle_t key1_semphr;

void bsp_gpio_init(void)
{
    key1_semphr = xSemaphoreCreateBinary(); // create semphr
    configASSERT(key1_semphr != NULL);
}

void bsp_led_set(led_t led, bool on)
{
    HAL_GPIO_WritePin(led_port[led], led_pin[led], on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void bsp_buzzer_set(bool on)
{
    HAL_GPIO_WritePin(BUZZER_GPIO_PORT, BUZZER_PIN, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void bsp_heartbeat_toggle(void)
{
    HAL_GPIO_TogglePin(LED4_GPIO_PORT, LED4_PIN);
}

bool bsp_key1_is_down(void)
{
    return HAL_GPIO_ReadPin(KEY1_GPIO_PORT, KEY1_PIN) == GPIO_PIN_RESET;
}

// EXTI Callback
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    BaseType_t woken = pdFALSE; 

    if (GPIO_Pin == KEY1_PIN && key1_semphr != NULL) {
        xSemaphoreGiveFromISR(key1_semphr, &woken);  
    }

    portYIELD_FROM_ISR(woken);
}

bool bsp_key1_wait_press(uint32_t timeout_ms)
{
    if (xSemaphoreTake(key1_semphr, pdMS_TO_TICKS(timeout_ms)) != pdTRUE)
        return false;

    vTaskDelay(pdMS_TO_TICKS(20));      // debounce
    xSemaphoreTake(key1_semphr, 0);        // Clear semphr signal
    return bsp_key1_is_down();
}