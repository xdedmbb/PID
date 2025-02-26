/*
 * keyled.h
 *      Date  : 25.2.24
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#ifndef __KEYLED_H__
#define __KEYLED_H__
#include "main.h"

#ifdef LED1_Pin
    #define LED1_ON()     HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_RESET)
    #define LED1_OFF()    HAL_GPIO_WritePin(LED1_GPIO_Port,LED1_Pin,GPIO_PIN_SET)
    #define LED1_TOGGLE() HAL_GPIO_TogglePin(LED1_GPIO_Port,LED1_Pin)
#endif

#define  KEY_ON    GPIO_PIN_RESET
#define  KEY_OFF   GPIO_PIN_SET

typedef struct {
    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;
    uint32_t KeyMask;
    void (*KeyAction)(void);
}KEY;
#define KEYNUMMER 8
/*-------------------------------------------------------------*/
/**
 * KeyValue值的含义
 * 初始状态            0000 0000 0000 0000 0000 0000 0000 0000---32bit
 * K1按下             0000 0000 0000 0000 0000 0000 0000 0001
 * K3按下             0000 0000 0000 0000 0000 0000 0000 0100
 * K1K3都按下         0000 0000 0000 0000 0000 0000 0000 0101
 */
//这边只定义了8个按键，按需添加
#define  K1_MASK       ((uint32_t)0x0001)   /* key1 MASK */
#define  K2_MASK       ((uint32_t)0x0002)   /* key2 MASK */
#define  K3_MASK       ((uint32_t)0x0004)   /* key3 MASK */
#define  K4_MASK       ((uint32_t)0x0008)   /* key4 MASK */
#define  K5_MASK       ((uint32_t)0x0010)   /* key5 MASK */
#define  K6_MASK       ((uint32_t)0x0020)   /* key6 MASK */
#define  K7_MASK       ((uint32_t)0x0040)   /* key7 MASK */
#define  K8_MASK       ((uint32_t)0x0080)   /* key8 MASK */
//自行扩展
#define  KEY_MASK      ((uint32_t)0x00FF)   /* all key MASK */

#define IS_KEYMASK(mask)           (((((uint32_t)mask) & GPIO_PIN_MASK ) != 0x00u) && ((((uint32_t)mask) & ~GPIO_PIN_MASK) == 0x00u))
/**
 * @note 使用前需要对按键进行注册
 * @note 按键扫描与读取分离
 * @note 所有按键读取均是松手反馈
 * @note 只能实现对所有按键的轮询操作
 */
uint8_t Key_Register(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin,uint32_t KeyMask,void (*KeyAction)(void));
void Key_Read_block(void);
void Key_Read_unblock(uint32_t division);
uint32_t Key_Flag_Receive(void);
void Key_Flag_Action(uint32_t KeyFlag);
#endif /*__ KEYLED_H__ */