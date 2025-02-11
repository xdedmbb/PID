#ifndef __KEYLED_H__
#define __KEYLED_H__
#include "main.h"

#ifdef LED1_Pin
    #define LED1_ON()     HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_RESET)
    #define LED1_OFF()    HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_SET)
    #define LED1_TOGGLE() HAL_GPIO_TogglePin(LED1_GPIO_Port,LED1_Pin)
#endif


#define KEY_ON     GPIO_PIN_RESET
#define KEY_OFF    GPIO_PIN_SET


uint32_t ReadKey_block(void);
uint32_t ReadKey_unblock(void);

#endif /*__ KEYLED_H__ */