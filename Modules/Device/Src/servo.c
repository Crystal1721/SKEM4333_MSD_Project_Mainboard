#include "servo.h"

void servo_set_angle(servo_t *s, float deg)
{
    if (deg < s->min_deg) deg = s->min_deg;
    if (deg > s->max_deg) deg = s->max_deg;
    s->angle = deg;

    float dir = s->reverse ? -1.0f : 1.0f;
    float us  = s->center_us + dir * deg * s->us_per_deg;
    bsp_pwm_set_us(s->ch, (uint16_t)(us + 0.5f));
}

void servo_move(servo_t *s, float delta_deg)
{
    servo_set_angle(s, s->angle + delta_deg);
}   