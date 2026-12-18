#include "task_comm.h"

#include "FreeRTOS.h"
#include "task.h"

#include "bsp_usb.h"
#include "protocol.h"
#include "task_alarm.h"
#include "task_gimbal.h"

#define COMM_TASK_STACK_SIZE  256       
#define COMM_TASK_PRIORITY    3
#define COMM_READ_TIMEOUT_MS  100

static TaskHandle_t comm_task_handle = NULL;
static protocol_parser_t usb_parser;

static void handle_frame(const protocol_frame_t *f)
{
    target_t target;

    switch (f->type) {
    case PROTOCOL_TYPE_TARGET:
        if (protocol_decode_target(f, &target)) {
            task_gimbal_update(&target);
            task_alarm_update(&target);
        }
        break;

    default:         
        break;
    }
}

static void comm_task(void *arg)
{
    (void)arg;
    uint8_t          buf[64];
    protocol_frame_t frame;

    protocol_parser_reset(&usb_parser);

    for (;;) {
        size_t n = bsp_usb_read(buf, sizeof(buf), COMM_READ_TIMEOUT_MS);

        for (size_t i = 0; i < n; i++) {
            if (protocol_parse_byte(&usb_parser, buf[i], &frame))
                handle_frame(&frame);
        }
    }
}

void task_comm_init(void)
{
    BaseType_t ok = xTaskCreate(
        comm_task,
        "comm",
        COMM_TASK_STACK_SIZE,
        NULL,
        COMM_TASK_PRIORITY,
        &comm_task_handle
    );
    configASSERT(ok == pdPASS);
}