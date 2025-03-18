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

typedef struct {
    float previous2;//增量式PID要用
    float previous;
    float current;
    float integral;
}PID_Error;
typedef struct {
    float kp;
    float ki;
    float kd;
    float filter_for_D;//微分先行的互补滤波器的参数
//    @note 当误差小于容忍范围时清零
    float error_tolerance_range;//误差容忍范围
    float Gearshift_Integral;//变速积分的比例系数
}PID_Parameter;
typedef  struct {
    float target;//PID目标值
    float actual;//PID实际输入值
    float actual_previous;//PID上次实际输入值  -- 用于微分先行
    float actual_previous2;//PID上次实际输入值 -- 用于增量式PID微分先行
}PID_Input;
typedef  struct {
    float value;
    float offset;
    float variation;//增量式PID要用
    float upper_limit;//输出限幅用
    float D;//微分先行的D项部分
}PID_Output;
typedef void (*Pid_Control)(float);
typedef float (*Pid_Gearshift_Integral)(float);
typedef struct {
    PID_Input  input;
    PID_Output output;
    PID_Parameter parameter;
    PID_Error error;
    Pid_Control pidControl;
    Pid_Gearshift_Integral pidGearshiftIntegral;
}PID;

void PID_Init(PID* pid,float kp,float ki,float kd,float output_offset,float output_upper_limit,float parameter_filter_for_D,float error_tolerance_range,Pid_Control pidControl,Pid_Gearshift_Integral pidGearshiftIntegral);
void PID_Parameter_Set(PID* pid,float kp,float ki,float kd);
void PID_Target_Set(PID* pid,float target);
float PID_Target_Get(PID pid);
float PID_Output_Get(PID pid);
void PID_Regulation_Position(PID* pid,float actual);
void PID_Regulation_Incremental(PID* pid,float actual);

#endif /* __PID_H_ */
