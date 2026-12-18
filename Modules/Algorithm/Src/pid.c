#include "pid.h"

static float clamp(float x, float limit)
{
    if (x >  limit) return  limit;
    if (x < -limit) return -limit;
    return x;
}

void pid_reset(pid_ctrl_t *p)
{
    p->integral = 0.0f;
    p->last_err = 0.0f;
    p->first    = 1;
}

float pid_calc(pid_ctrl_t *p, float err, float dt)
{
    if (dt <= 0.0f)
        return 0.0f;

    if (err > -p->deadband && err < p->deadband)
        err = 0.0f;

    /* P */
    float p_out = p->kp * err;

    /* I */
    p->integral = clamp(p->integral + err * dt, p->i_max);
    float i_out = p->ki * p->integral;

    /* D */
    float d_out = 0.0f;
    if (!p->first)
        d_out = p->kd * (err - p->last_err) / dt;

    p->last_err = err;
    p->first    = 0;

    return clamp(p_out + i_out + d_out, p->out_max);
}