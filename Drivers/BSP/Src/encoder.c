/*
 * encoder.c
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#include <encoder.h>
/**
 * 编码器的初始化
 */
void Encoder_init(void){
    HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_ALL);
}
/**
 * 读取编码器的值但不清零
 * @return 无符号整形数和计数寄存器的值一样
 */
uint16_t Encoder_Read(void){
    return __HAL_TIM_GET_COUNTER(&htim3);
}
/**
 * 读取编码器的值并清零
 * @return 有符号整形数和计数寄存器的值不一样
 */
int16_t Encoder_Read_and_clear(void){
    int16_t count =  __HAL_TIM_GET_COUNTER(&htim3);
    __HAL_TIM_SET_COUNTER(&htim3,0);
    return count;
}