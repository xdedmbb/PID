#include "keyled.h"

/**
 * 阻塞读取按键值
 * @return KEYON/KEYOFF
 */
uint32_t ReadKey_block(void){
    uint32_t keyvalue = KEY_OFF;
#ifdef K1_Pin
    if (HAL_GPIO_ReadPin(K1_GPIO_Port, K1_Pin) == KEY_ON) {
        delay_ms(20);
        if (HAL_GPIO_ReadPin(K1_GPIO_Port, K1_Pin) == KEY_ON) {
            keyvalue = KEY_ON;
            while (HAL_GPIO_ReadPin(K1_GPIO_Port, K1_Pin) == KEY_ON);
        }
    }
#endif
#ifdef K2_Pin
    if (HAL_GPIO_ReadPin(K2_GPIO_Port, K2_Pin) == KEY_ON) {
        delay_ms(20);
        if (HAL_GPIO_ReadPin(K2_GPIO_Port, K2_Pin) == KEY_ON) {
            keyvalue = KEY_ON;
            while (HAL_GPIO_ReadPin(K2_GPIO_Port, K2_Pin) == KEY_ON);
        }
    }
#endif
    return keyvalue;
}
uint32_t ReadKey_unblock(void){
    uint32_t keyvalue = KEY_OFF;
    if(HAL_GPIO_ReadPin(K1_GPIO_Port,K1_Pin) == KEY_ON){
        delay_ms(20);
        if(HAL_GPIO_ReadPin(K1_GPIO_Port,K1_Pin) == KEY_ON){
            keyvalue = KEY_ON;
            while(HAL_GPIO_ReadPin(K1_GPIO_Port,K1_Pin) == KEY_ON);
        }
    }
    return keyvalue;
}

