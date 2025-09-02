/*
 * kalman_filter.h
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.1
 *  @note 可实现对单变量的动态跟踪和稳定时的滤波
 */

#ifndef __kalman_filter_H_
#define __kalman_filter_H_

#include "main.h"

// 估计值
typedef struct
{
    float last;
    float current;
} Kalman_Estimate;

typedef struct
{
    float measure; // 观测值
    Kalman_Estimate estimate;
} Kalman_Value;
typedef struct
{
    float measure;  // 测量误差
    float estimate; // 估计误差
} Kalman_Error;

typedef struct
{
    Kalman_Value value;
    Kalman_Error error;
    float Gain;               // 卡尔曼系数
    float error_estimate_buf; // 添加动态估计误差缓冲区
} Kalman;

void Kalman_Error_Set(Kalman *kalman, float error_estimate, float error_measure);
void Kalman_calculate(Kalman *kalman, float value_measure);
float Kalman_Value_Estimate_Get(Kalman kalman);
void Kalman_Init(Kalman *kalman, float initial_estimate, float error_estimate, float error_measure);

#endif /* __kalman_filter_H_ */
