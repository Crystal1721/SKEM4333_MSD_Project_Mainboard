#ifndef MODULES_ALGORITHM_PID_H_
#define MODULES_ALGORITHM_PID_H_

typedef struct {
    
    float kp;
    float ki;
    float kd;
    float out_max;      
    float i_max;       
    float deadband;    

    float integral;
    float last_err;
    int   first;      
} pid_ctrl_t;

void  pid_reset(pid_ctrl_t *p);
float pid_calc(pid_ctrl_t *p, float err, float dt);

#endif // MODULES_ALGORITHM_PID_H_