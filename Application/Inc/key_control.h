/**
 * @file key_control.h
 * @brief 按键控制相关功能接口头文件
 * @author 废话文学创始人
 * @version 1.0
 * @date 2024-07-14
 */

#ifndef __KEY_CONTROL_H_
#define __KEY_CONTROL_H_

#include "main.h"

/**
 * @brief 按键初始化
 * @note 注册各按键及其回调函数
 */
void Key_Init(void);

/**
 * @brief 按键动作处理
 * @note 根据按键标志位调用对应回调函数
 */
void Key_Action(void);

#endif /* __KEY_CONTROL_H_ */
