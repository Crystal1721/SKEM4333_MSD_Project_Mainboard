#include "app_main.h"

#include "bsp_gpio.h"
#include "bsp_pwm.h"
#include "bsp_usb.h"
#include "task_alarm.h"
#include "task_comm.h"
#include "task_gimbal.h"
#include "task_system.h"

void app_main_init(void)
{
    bsp_gpio_init();
    bsp_pwm_init();
    bsp_usb_init();

    task_gimbal_init();     
    task_alarm_init();
    task_comm_init();
    task_system_init();
}