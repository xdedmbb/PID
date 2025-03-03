/*
 * pid.h
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#ifndef __pid_H_
#define __pid_H_

#include "main.h"

//#define PID_INCREMENT_ENABLE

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
