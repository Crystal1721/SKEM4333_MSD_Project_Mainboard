#ifndef APP_TASK_GIMBAL_H_
#define APP_TASK_GIMBAL_H_

#include "protocol.h"

void task_gimbal_init(void);
void task_gimbal_update(const target_t *target);

#endif // APP_TASK_GIMBAL_H_