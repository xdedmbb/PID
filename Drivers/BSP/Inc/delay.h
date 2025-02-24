/*
 * delay.h
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#ifndef __DELAY_H_
#define __DELAY_H_

#include "main.h"

void HAL_DWT_init(void);
void HAL_DWT_Delay_us(uint32_t nus);
void HAL_DWT_Delay_ms(uint32_t nms);
void delay_ns(uint32_t nns);
void delay_ms(uint32_t nms);
#endif /* __DELAY_H_ */
