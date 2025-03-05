/*
 * pid.c
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 * @note 位置式pid/增量式pid
 */
#include <pid.h>
#include <stdlib.h>
#include "math.h"

float C = 0;
float a = 0.6;
float D_output = 0;
float D_output_2 = 0;
float D_output_3 = 0;
PID pid = {0};

///**
// * 对外提供的PidControl函数的设置
// * @param pidControl
// */
//static void Pid_Control_Set(Pid_Control pidControl){
//    pid.pidControl = pidControl;
//}
/**
 * PID初始化函数
 * @param kp
 * @param ki
 * @param kd
 * @param pidControl
 */
void PID_Init(float kp,float ki,float kd,Pid_Control pidControl){
    pid.parameter.kp = kp;
    pid.parameter.ki = ki;
    pid.parameter.kd = kd;
    if(pidControl != NULL)
        pid.pidControl  = pidControl;
}
/**
 * PID参数修改
 * @param kp
 * @param ki
 * @param kd
 */
void PID_Parameter_Set(float kp,float ki,float kd){
    pid.parameter.kp = kp;
    pid.parameter.ki = ki;
    pid.parameter.kd = kd;
}
/**
 * 获取PID参数
 * @return PID参数结构体
 */
PID_Parameter PID_Parameter_Get(void){
    return pid.parameter;
}
/**
 * 对外提供的Target接口
 * @param target
 */
void PID_Target_Set(float target){
    pid.target = target;
}
float PID_Target_Get(void){
    return pid.target;
}
/**
 * 对外提供的Target接口
 * @return output
 */
float PID_Output_Get(void){
    return pid.output;
}
/**
 * PID调控
 * @param actual
 * @note  需要间隔ms级执行PID调控
 */
void PID_Regulation(float actual){
    //获取当前实际值
    pid.actual_previous = pid.actual;
    pid.actual = actual;
    //误差计算
#ifdef PID_INCREMENT_ENABLE
    pid.error.previous2 = pid.error.previous;
#endif
    pid.error.previous  = pid.error.current;
    pid.error.current   = pid.target - pid.actual;
#ifdef PID_INCREMENT_ENABLE
    if((fabs((double)(pid.parameter.ki)) > KI_Fault_Tolerance_Range)&&(abs((int)(pid.error.current)) <= Error_Fault_Tolerance_Range))
        pid.error.current = 0;
    pid.output_variation =
            pid.parameter.kp * (pid.error.current - pid.error.previous) +
            pid.parameter.ki * pid.error.current +
            pid.parameter.kd * (pid.error.current - 2 * pid.error.previous + pid.error.previous2);
    pid.output = pid.output + pid.output_variation;
#else
    //误差积分
    if((fabs((double)(pid.parameter.ki)) > KI_Fault_Tolerance_Range)&&(abs((int)(pid.error.current)) >= Error_Fault_Tolerance_Range)) {
        //变速积分
        C = FUNCTION(pid.error.current);
        pid.error.integral += C * pid.error.current;
    }
    //微分先行以及不完全微分
    D_output_2 = pid.parameter.kd * (pid.error.current - pid.error.previous);
    D_output_3 = -pid.parameter.kd * (pid.actual - pid.actual_previous);
    D_output = -((1-a) * pid.parameter.kd * (pid.actual - pid.actual_previous) + a * D_output);
    //pid计算
    pid.output =
            pid.parameter.kp * pid.error.current +
            pid.parameter.ki * pid.error.integral +
            D_output;
#endif
    //输出限幅
    if(pid.output >= Output_Upper_Limit)
        pid.output = Output_Upper_Limit;
    else if(pid.output <= -Output_Upper_Limit)
        pid.output = -Output_Upper_Limit;
    //进行实际的PID控制
    pid.pidControl(pid.output);
}

