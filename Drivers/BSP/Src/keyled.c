/*
 * keyled.c
 *      Date  : 25.2.24
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#include "keyled.h"

uint32_t KeyFlag = 0x0000;
uint32_t LastKeysValue = 0 ,CurKeysValue = 0;

/**
 * 阻塞读取某一按键值
 * @param GPIOx：      按键对应的GPIO端口 
 * @param GPIO_Pin：   按键对应的GPIO引脚 
 * @param KeyMask：    使用哪一位记录按键是否被按下
 */
static void ReadOneKey_block(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin,uint32_t KeyMask){
    if (HAL_GPIO_ReadPin(GPIOx,GPIO_Pin) == KEY_ON) {
        delay_ms(20);
        if (HAL_GPIO_ReadPin(GPIOx,GPIO_Pin) == KEY_ON) {
            KeyFlag = KeyFlag|(KeyMask);
            while (HAL_GPIO_ReadPin(GPIOx,GPIO_Pin) == KEY_ON);
        }
    }
}
/**
 * 阻塞读取所有按键值
 * @return  KeyFlag
 */
void ReadKey_block(void){
#ifdef K1_Pin
    ReadOneKey_block(K1_GPIO_Port,K1_Pin,K1_MASK);
#endif
#ifdef K2_Pin
    ReadOneKey_block(K2_GPIO_Port,K2_Pin,K2_MASK);
#endif
#ifdef K3_Pin
    ReadOneKey_block(K3_GPIO_Port,K3_Pin,K3_MASK);
#endif
#ifdef K4_Pin
    ReadOneKey_block(K4_GPIO_Port,K4_Pin,K4_MASK);
#endif
}
/**
 * 非阻塞读取某一按键值
 * @param GPIOx：      按键对应的GPIO端口
 * @param GPIO_Pin：   按键对应的GPIO引脚
 * @param KeyMask：    使用哪一位记录按键是否被按下
 * @return
 */
static void ReadOneKey_unblock(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin,uint32_t KeyMask){
    if(HAL_GPIO_ReadPin(GPIOx,GPIO_Pin)==KEY_ON)
        CurKeysValue = CurKeysValue|(KeyMask);
    else
        CurKeysValue = CurKeysValue&(~KeyMask);
    if(((CurKeysValue&KeyMask)==0)&&((LastKeysValue&KeyMask)!=0))
        KeyFlag = KeyFlag|(KeyMask);
}
/**
 * 非阻塞式按键扫描
 * @param division 控制函数的实际执行次数
 * @note  无滤波算法，当实际扫描间隔大于与20ms即可去抖
 * @note  建议扫描时间在20ms~100ms内
 */
void ReadKey_unblock(uint32_t division){
    static uint32_t count = 0;
    count ++;
    if(count >= division){
        count = 0;
        LastKeysValue = CurKeysValue;
#ifdef K1_Pin
        ReadOneKey_unblock(K1_GPIO_Port,K1_Pin,K1_MASK);
#endif
#ifdef K2_Pin
        ReadOneKey_unblock(K2_GPIO_Port,K2_Pin,K2_MASK);
#endif
#ifdef K3_Pin
        ReadOneKey_unblock(K3_GPIO_Port,K3_Pin,K3_MASK);
#endif
#ifdef K4_Pin
        ReadOneKey_unblock(K4_GPIO_Port,K4_Pin,K4_MASK);
#endif
    }
}
/**
 * 读取按键值并清零
 * @return KeyFlag
 */
uint32_t KeyFlag_Receive(void){
    uint32_t temp;
    temp = KeyFlag;
    KeyFlag = 0x0000;
    return temp;
}
__weak void K1_Action();
__weak void K2_Action();
__weak void K3_Action();
__weak void K4_Action();
/**
 * 按键单击处理,使用回调函数
 * @param KeyFlag
 */
void ActionKeyFlag(uint32_t KeyFlag){
#ifdef K1_Pin
    if(KeyFlag & K1_MASK){
        K1_Action();
    }
#endif
#ifdef K2_Pin
    if(KeyFlag & K2_MASK){
        K2_Action();
    }
#endif
#ifdef K3_Pin
    if(KeyFlag & K3_MASK){
        K3_Action();
    }
#endif
#ifdef K4_Pin
    if(KeyFlag & K4_MASK){
        K4_Action();
    }
#endif
}