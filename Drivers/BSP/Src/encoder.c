/*
 * encoder.c
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#include <encoder.h>

void Encoder_init(void){
    HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_ALL);
}

uint16_t Encoder_Read(void){
    return __HAL_TIM_GET_COUNTER(&htim3);
}

int16_t Encoder_Read_and_clear(void){
    int16_t count =  __HAL_TIM_GET_COUNTER(&htim3);
    __HAL_TIM_SET_COUNTER(&htim3,0);
    return count;
}