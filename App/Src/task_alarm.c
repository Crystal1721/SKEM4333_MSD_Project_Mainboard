#include "task_alarm.h"

#include <stdbool.h>

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include "bsp_gpio.h"

#define ALARM_TASK_STACK_SIZE  256      
#define ALARM_TASK_PRIORITY    2
#define ALARM_PERIOD_MS        100      // 也是 buzzer Tempo
#define ALARM_LOST_MS          500      // No new data cuming, assuming monky isrun away

static TaskHandle_t  alarm_task_handle = NULL;
static QueueHandle_t alarm_queue = NULL;

/* ---------- Task ---------- */
static void alarm_task(void *arg)
{
    (void)arg;
    target_t target;
    bool monkey = false;
    bool beep = false;
    TickType_t last_seen = 0;

    for (;;) {

        if (xQueueReceive(alarm_queue, &target, pdMS_TO_TICKS(ALARM_PERIOD_MS)) == pdTRUE) {
            monkey = target.detected;
            if (monkey)
                last_seen = xTaskGetTickCount();
        }

        if (monkey && (xTaskGetTickCount() - last_seen > pdMS_TO_TICKS(ALARM_LOST_MS)))
            monkey = false;

        beep = monkey ? !beep : false;

        bsp_led_set(LED_2, !monkey);    
        bsp_led_set(LED_3, monkey);     
        bsp_buzzer_set(beep);          
    }
}

void task_alarm_init(void)
{
    alarm_queue = xQueueCreate(1, sizeof(target_t));
    configASSERT(alarm_queue != NULL);

    BaseType_t ok = xTaskCreate(
        alarm_task,
        "alarm",
        ALARM_TASK_STACK_SIZE,
        NULL,
        ALARM_TASK_PRIORITY,
        &alarm_task_handle
    );
    configASSERT(ok == pdPASS);
}

void task_alarm_update(const target_t *target)
{
    if (alarm_queue != NULL)
        xQueueOverwrite(alarm_queue, target);   
}