/*
 * delay.c
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#include <key_control.h>

void K1_Action() {
    LED1_TOGGLE();
}

void K2_Action() {
    LED1_TOGGLE();
}

void K3_Action() {
    LED1_TOGGLE();
}

void K4_Action() {
    LED1_TOGGLE();
}

void Key_Init(void){
    Key_Register(K1_GPIO_Port, K1_Pin, K1_MASK, K1_Action);
    Key_Register(K2_GPIO_Port, K2_Pin, K2_MASK, K2_Action);
    Key_Register(K3_GPIO_Port, K3_Pin, K3_MASK, K3_Action);
    Key_Register(K4_GPIO_Port, K4_Pin, K4_MASK, K4_Action);
}

void Key_Action(void){
    Key_Flag_Action(Key_Flag_Receive());
}