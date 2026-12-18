#include "task_system.h"

#include <stdbool.h>

#include "FreeRTOS.h"
#include "task.h"

#include "bsp_gpio.h"
#include "task_alarm.h"
#include "task_gimbal.h"

/* ---------- Config ---------- */
#define SYSTEM_TASK_STACK_SIZE  256     // words
#define SYSTEM_TASK_PRIORITY    1
#define SYSTEM_PERIOD_MS        100
#define HEARTBEAT_DIV           5       // 5 x 100 ms = toggle every 500 ms

#define USE_FAKE_TARGET         0       // 1 = KEY1 sends fake target, 0 = use PC data

/* ---------- Private variables ---------- */
static TaskHandle_t system_task_handle = NULL;

/* ---------- Task ---------- */
static void system_task(void *arg)
{
    (void)arg;
    bool key_toggle = false;
    int  count = 0;

    for (;;) {
        if (bsp_key1_wait_press(SYSTEM_PERIOD_MS)) {
            key_toggle = !key_toggle;
            bsp_led_set(LED_1, key_toggle);
        }

#if USE_FAKE_TARGET
        target_t fake = { .detected = key_toggle, .err_x = 50, .err_y = 0 };
        task_gimbal_update(&fake);
        task_alarm_update(&fake);
#endif

        if (++count >= HEARTBEAT_DIV) {
            count = 0;
            bsp_heartbeat_toggle();
        }
    }
}

/* ---------- Public functions ---------- */
void task_system_init(void)
{
    BaseType_t ok = xTaskCreate(
        system_task,
        "system",
        SYSTEM_TASK_STACK_SIZE,
        NULL,
        SYSTEM_TASK_PRIORITY,
        &system_task_handle
    );
    configASSERT(ok == pdPASS);
}