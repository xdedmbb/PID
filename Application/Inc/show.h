/**
 * @file show.h
 * @brief OLED显示相关功能接口头文件
 * @author 废话文学创始人
 * @version 1.0
 * @date 2024-07-14
 */

#ifndef __SHOW_H_
#define __SHOW_H_

#include "main.h"

/**
 * @brief OLED显示初始化
 * @note 设置字体并清空显示缓冲区
 */
void show_init(void);

/**
 * @brief OLED显示主界面
 * @note 显示速度控制相关参数
 */
void show(void);

#endif /* __SHOW_H_ */
