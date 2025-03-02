/*
 * kalman_filter.c
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */
#include <kalman_filter.h>
#include "math.h"

Kalman kalman = {0};

/**
 * 设置初始状态的估计误差和观测误差
 * @param error_estimate
 * @param error_measure
 * @note  估计误差动态变化
 * @note  观测误差一般不变
 */
void Kalman_Error_Set(float error_estimate,float error_measure){
    kalman.error.estimate = error_estimate;
    kalman.error.measure  = error_measure;
}
/**
 * 设置观测量
 * @param value_measure
 */
static void Kalman_Value_Measure_Set(float value_measure){
    kalman.value.measure = value_measure;
}
/**
 * 更新卡尔曼系数
 */
static void Kalman_Gain_Update(void){
    kalman.Gain = kalman.error.estimate/(kalman.error.estimate + kalman.error.measure);
}
/**
 * 更新当前估计值
 */
static void Kalman_Value_Estimate_Update(void){
//    当前估计值 = 上一次估计值 + 卡尔曼系数*（当前测量值 - 上一次估计值）
    kalman.value.estimate.current = kalman.value.estimate.last + kalman.Gain * (kalman.value.measure - kalman.value.estimate.last);
}
/**
 * 更新估计误差
 */
static void Kalman_Error_Estimate_Update(void){
    kalman.error.estimate = (1.0 - kalman.Gain) * kalman.error.estimate;
}
/**
 * 卡尔曼滤波算法
 * @param value_measure 测量到的观测值
 * @note  在计算前调用Kalman_Error_Set来设置参数
 */
void Kalman_calculate(float value_measure){
    Kalman_Value_Measure_Set(value_measure);
    Kalman_Gain_Update();
    Kalman_Value_Estimate_Update();
    Kalman_Error_Estimate_Update();
}
/**
 * 获取当前的估计值
 * @return 本次计算后的估计值
 * @note   如果实际值不变估计值应当有收敛的趋势
 */
float Kalman_Value_Estimate_Get(void){
    return kalman.value.estimate.current;
}