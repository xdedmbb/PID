#include "keyled.h"

uint32_t KeyValue = 0x0000;
uint32_t LastKeys = 0 ,CurKeys = 0;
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
            KeyValue = KeyValue|(KeyMask);
            while (HAL_GPIO_ReadPin(GPIOx,GPIO_Pin) == KEY_ON);
        }
    }
}
/**
 * 阻塞读取所有按键值
 * @return  KeyValue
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
        CurKeys = CurKeys|(KeyMask);
    else
        CurKeys = CurKeys&(~KeyMask);
    if(((CurKeys&KeyMask)==0)&&((LastKeys&KeyMask)!=0))
        KeyValue = KeyValue|(KeyMask);
}
/**
 * 非阻塞式按键扫描
 * @param division 控制函数的实际执行次数
 * @note  无滤波算法，当实际扫描间隔大于与20ms即可去抖
 */
void ReadKey_unblock(uint32_t division){
    static uint32_t count = 0;
    count ++;
    if(count >= division){
        count = 0;
        LastKeys = CurKeys;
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
 * @return KeyValue
 */
uint32_t KeyState_Receive(void){
    uint32_t temp;
    temp = KeyValue;
    KeyValue = 0x0000;
    return temp;
}
__weak void K1_Action();
__weak void K2_Action();
__weak void K3_Action();
__weak void K4_Action();
/**
 * 按键处理
 * @param KeyValue
 */
void ActionKeyState(uint32_t KeyValue){
#ifdef K1_Pin
    if(KeyValue & K1_MASK){
        K1_Action();
    }
#endif
#ifdef K2_Pin
    if(KeyValue & K1_MASK){
        K2_Action();
    }
#endif
#ifdef K3_Pin
    if(KeyValue & K3_MASK){
        K3_Action();
    }
#endif
#ifdef K4_Pin
    if(KeyValue & K4_MASK){
        K4_Action();
    }
#endif
}