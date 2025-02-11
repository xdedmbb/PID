/*
 * delay.h
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#ifndef INC_DELAY_H_
#define INC_DELAY_H_

#include <stm32f1xx_hal.h>
#include <stm32f1xx_hal_rcc.h>
#include <core_cm3.h>

void HAL_DWT_init(void);
void HAL_DWT_Delay_us(uint32_t nus);
void HAL_DWT_Delay_ms(uint32_t nms);
void delay_ns(uint32_t nns);
void delay_ms(uint32_t nms);
#endif /* INC_DELAY_H_ */
