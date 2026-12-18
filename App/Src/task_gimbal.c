#include "task_gimbal.h"

#include <stdbool.h>

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include "app_config.h"
#include "pid.h"
#include "servo.h"

#define GIMBAL_TASK_STACK_SIZE  256     // words
#define GIMBAL_TASK_PRIORITY    4
#define GIMBAL_PERIOD_MS        20      // 50 Hz，same with servo

typedef enum { 
    GIMBAL_PATROL = 0, 
    GIMBAL_TRACK 
} gimbal_state_t;

static TaskHandle_t  gimbal_task_handle = NULL;
static QueueHandle_t gimbal_queue = NULL;

// TODO: servo_t for pan / tilt (parameters from app_config.h)
// TODO: pid_ctrl_t for pan / tilt (parameters from app_config.h)

static void patrol_step(void)
{
    // TODO: Patrol when no monkey
}

static void track_step(const target_t *t, float dt)
{
    (void)t;
    (void)dt;
     // TODO: Use PID on err_x / err_y to bring the target to the image center
}

/* ---------- Task ---------- */
static void gimbal_task(void *arg)
{
    (void)arg;
    gimbal_state_t state = GIMBAL_PATROL;
    target_t   t;
    TickType_t wake = xTaskGetTickCount();

    // TODO: Init Servo to centre

    for (;;) {
        bool seen = (xQueueReceive(gimbal_queue, &t, 0) == pdTRUE) && t.detected;

        switch (state) {
        case GIMBAL_PATROL:
            // TODO: Target seen -> reset PIDs, switch to TRACK; otherwise patrol_step()
            break;

        case GIMBAL_TRACK:
            // TODO: New frame -> track_step(); no target for TRACK_LOST_MS -> back to PATROL
            break;
        }
        (void)seen;     // Remove once the logic above is written

        vTaskDelayUntil(&wake, pdMS_TO_TICKS(GIMBAL_PERIOD_MS));
    }
}

void task_gimbal_init(void)
{
    gimbal_queue = xQueueCreate(1, sizeof(target_t));
    configASSERT(gimbal_queue != NULL);

    BaseType_t ok = xTaskCreate(
        gimbal_task,
        "gimbal",
        GIMBAL_TASK_STACK_SIZE,
        NULL,
        GIMBAL_TASK_PRIORITY,
        &gimbal_task_handle
    );
    configASSERT(ok == pdPASS);
}

void task_gimbal_update(const target_t *target)
{
    if (gimbal_queue != NULL)
        xQueueOverwrite(gimbal_queue, target);
}