/*
 * pid.h
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#ifndef __PID_H_
#define __PID_H_

#include "main.h"

//#define PID_INCREMENT_ENABLE
//根据你的测量波动范围来定
//这边我为电压测量加了滤波 | 值的波动范围比较小
#define KI_Fault_Tolerance_Range        0.003
#define Error_Fault_Tolerance_Range     3
#define FUNCTION(x)                     1.0/(0.2 * fabs(x) + 1)
//#define FUNCTION(x)                   1
#define Output_Upper_Limit              100

typedef struct {
    float previous2;
    float previous;
    float current;
    float integral;
}PID_Error;
typedef struct {
    float kp;
    float ki;
    float kd;
}PID_Parameter;
typedef void (*Pid_Control)(float);
typedef struct {
    float target;
    float actual;
    float actual_previous;
    float output;
    float output_variation;
    PID_Parameter parameter;
    PID_Error error;
    Pid_Control pidControl;
}PID;

void PID_Init(float kp,float ki,float kd,Pid_Control pidControl);
void PID_Parameter_Set(float kp,float ki,float kd);
PID_Parameter PID_Parameter_Get(void);
void PID_Target_Set(float target);
float PID_Target_Get(void);
void PID_Regulation(float actual);
float PID_Output_Get(void);
#endif /* __PID_H_ */
