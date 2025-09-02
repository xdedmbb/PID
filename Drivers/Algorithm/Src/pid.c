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

/**
 * PID 参数设置
 * @param pid
 * @param kp
 * @param ki
 * @param kd
 */
void PID_Parameter_Set(PID *pid, float kp, float ki, float kd)
{
    pid->parameter.kp = kp;
    pid->parameter.ki = ki;
    pid->parameter.kd = kd;
}
/**
 * 输出偏移设置
 * @param pid
 * @param offset
 * @note  offset的值变大  error_tolerance_range应相应变大
 */
static void PID_Output_Offset_Set(PID *pid, float offset)
{
    pid->output.offset = offset;
}
/**
 * 输出限幅上限设置
 * @param pid
 * @param output_upper_limit
 */
static void PID_OutPut_Upper_Limit_Set(PID *pid, float output_upper_limit)
{
    pid->output.upper_limit = output_upper_limit;
}
/**
 * 微分先行互补滤波器参数设置
 * @param pid
 * @param parameter_filter_for_D
 */
static void PID_Differential_Parameter_Set(PID *pid, float parameter_filter_for_D)
{
    pid->parameter.filter_for_D = parameter_filter_for_D;
}
/**
 * 误差容忍范围设置
 * @param pid
 * @param error_tolerance_range
 */
static void PID_Error_Tolerance_Range_Set(PID *pid, float error_tolerance_range)
{
    pid->parameter.error_tolerance_range = error_tolerance_range;
}
/**
 * PID初始化函数
 * @param kp
 * @param ki
 * @param kd
 * @param pidControl
 */
void PID_Init(PID *pid, float kp, float ki, float kd, float output_offset, float output_upper_limit, float parameter_filter_for_D, float error_tolerance_range, Pid_Control pidControl, Pid_Gearshift_Integral pidGearshiftIntegral)
{
    pid->parameter.kp = kp;
    pid->parameter.ki = ki;
    pid->parameter.kd = kd;
    PID_Output_Offset_Set(pid, output_offset);
    PID_OutPut_Upper_Limit_Set(pid, output_upper_limit);
    PID_Differential_Parameter_Set(pid, parameter_filter_for_D);
    PID_Error_Tolerance_Range_Set(pid, error_tolerance_range);
    if (pidControl != NULL)
        pid->pidControl = pidControl;
    if (pidGearshiftIntegral != NULL)
        pid->pidGearshiftIntegral = pidGearshiftIntegral;
}
/**
 * 对外提供的Target接口
 * @param target
 */
void PID_Target_Set(PID *pid, float target)
{
    pid->input.target = target;
}
float PID_Target_Get(PID pid)
{
    return pid.input.target;
}
/**
 * 对外提供的Target接口
 * @return output
 */
float PID_Output_Get(PID pid)
{
    return pid.output.value;
}
/**
 * PID输出限幅
 * @param pid
 */
static void PID_OutPut_Limit(PID *pid)
{
    if (pid->output.value >= pid->output.upper_limit)
        pid->output.value = pid->output.upper_limit;
    else if (pid->output.value <= -pid->output.upper_limit)
        pid->output.value = -pid->output.upper_limit;
}
/**
 * 微分先行和互补滤波 -- 位置式PID
 * @param pid
 */
static void PID_Differential_Independent_Position(PID *pid)
{
    pid->output.D = -((1 - pid->parameter.filter_for_D) * pid->parameter.kd * (pid->input.actual - pid->input.actual_previous) + pid->parameter.filter_for_D * pid->output.D);
}
/**
 * 误差过滤
 * @param pid
 * @note  过滤可容忍的误差
 */
static void PID_Error_Filter(PID *pid)
{
    if (abs((int)(pid->error.current)) <= (int)pid->parameter.error_tolerance_range)
    {
        pid->error.current = 0;
    }
}
/**
 * 变速积分
 * @param pid
 * @note  防止积分饱和 防止积分项累计过快
 */
static void PID_KI_Gearshift_Integral(PID *pid)
{
    if (fabs((double)(pid->parameter.ki)) > 0.01)
    {
        pid->parameter.Gearshift_Integral = pid->pidGearshiftIntegral(pid->error.current);
        pid->error.integral += pid->parameter.Gearshift_Integral * pid->error.current;
    }
}
/**
 * 输出偏移
 * @param pid
 * @note  用于克服静态摩擦力
 * @note  当输出值很小时，直接置零
 * @note  /10是因为偏移和死区的PWM比例大概是10:1
 */
static void PID_Output_Offset(PID *pid)
{
    if (pid->output.value >= pid->output.offset / 10)
    {
        pid->output.value = pid->output.value + pid->output.offset;
    }
    else if (pid->output.value <= pid->output.offset / 10)
    {
        pid->output.value = pid->output.value - pid->output.offset;
    }
    else
    {
        pid->output.value = 0;
    }
}
/**
 * PID调控 - 位置式
 * @param pid
 * @param actual
 * @note  需要间隔ms级执行PID调控
 */
void PID_Regulation_Position(PID *pid, float actual)
{
    // 获取当前实际值
    pid->input.actual_previous = pid->input.actual;
    pid->input.actual = actual;
    // 误差计算
    pid->error.previous = pid->error.current;
    pid->error.current = pid->input.target - pid->input.actual;
    // 误差积分
    // 误差过滤，过滤更极小的那部分误差
    PID_Error_Filter(pid);
    // 变速积分
    PID_KI_Gearshift_Integral(pid);
    // 微分先行以及不完全微分
    PID_Differential_Independent_Position(pid);
    // pid计算
    pid->output.value =
        pid->parameter.kp * pid->error.current +
        pid->parameter.ki * pid->error.integral +
        pid->output.D;
    // 输出偏移
    PID_Output_Offset(pid);
    // 输出限幅
    PID_OutPut_Limit(pid);
    // 进行实际的PID控制
    pid->pidControl(pid->output.value);
}
/**
 * 微分先行和互补滤波 -- 增量式PID
 * @param pid
 */
static void PID_Differential_Independent_Incremental(PID *pid)
{
    pid->output.D = -((1 - pid->parameter.filter_for_D) * pid->parameter.kd * (pid->input.actual - 2 * pid->input.actual_previous + pid->input.actual_previous2) + pid->parameter.filter_for_D * pid->output.D);
}
/**
 * PID调控 - 增量式
 * @param pid
 * @param actual
 * @note  需要间隔ms级执行PID调控
 */
void PID_Regulation_Incremental(PID *pid, float actual)
{
    // 获取当前实际值
    pid->input.actual_previous2 = pid->input.actual_previous;
    pid->input.actual_previous = pid->input.actual;
    pid->input.actual = actual;
    // 误差计算
    pid->error.previous2 = pid->error.previous;
    pid->error.previous = pid->error.current;
    pid->error.current = pid->input.target - pid->input.actual;
    // 误差过滤，过滤更极小的那部分误差
    PID_Error_Filter(pid);
    // 微分先行以及不完全微分
    PID_Differential_Independent_Incremental(pid);
    // pid计算
    pid->output.variation =
        pid->parameter.kp * (pid->error.current - pid->error.previous) +
        pid->parameter.ki * pid->error.current +
        pid->output.D;
    pid->output.value = pid->output.value + pid->output.variation;
    // 输出偏移
    PID_Output_Offset(pid);
    // 输出限幅
    PID_OutPut_Limit(pid);
    // 进行实际的PID控制
    pid->pidControl(pid->output.value);
}
