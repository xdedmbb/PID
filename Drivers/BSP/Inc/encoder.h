/*
 * encoder.h
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#ifndef __encoder_H_
#define __encoder_H_

#include "main.h"

void Encoder_init(void);
uint16_t Encoder_Read(void);
int16_t Encoder_Read_and_clear(void);

#endif /* __ENCODER_H_ */
