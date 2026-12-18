#ifndef APP_CONFIG_H_
#define APP_CONFIG_H_

/* ---------- Servo MG90S ---------- */
#define SERVO_US_PER_DEG    11.11f      // 180° Servo：2000 µs / 180°

#define PAN_CENTER_US       1500.0f
#define PAN_MIN_DEG         (-90.0f)    
#define PAN_MAX_DEG         90.0f

#define TILT_CENTER_US      1500.0f
#define TILT_MIN_DEG        (-90.0f)
#define TILT_MAX_DEG        90.0f

/* ---------- PID：Input pixel，Output Degree ---------- */
#define PID_PAN_KP          0.02f
#define PID_PAN_KI          0.0f
#define PID_PAN_KD          0.0f
#define PID_PAN_OUT_MAX     3.0f        // Max Turn 3° per step
#define PID_PAN_I_MAX       100.0f
#define PID_PAN_DEADBAND    5.0f        // ±5 pixel 

#define PID_TILT_KP         0.02f
#define PID_TILT_KI         0.0f
#define PID_TILT_KD         0.0f
#define PID_TILT_OUT_MAX    3.0f
#define PID_TILT_I_MAX      100.0f
#define PID_TILT_DEADBAND   5.0f

/* ---------- Patrol / Track ---------- */
#define PATROL_STEP_DEG     0.5f        // deg per 20 ms, about 25 deg/s
#define TRACK_LOST_MS       500         // no target this long -> back to patrol

#endif // APP_CONFIG_H_