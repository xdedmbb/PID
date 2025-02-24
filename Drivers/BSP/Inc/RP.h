/*
 * RP.h
 *
 *  Created on: 25.2.24
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#ifndef __RP_H_
#define __RP_H_

#include "main.h"
//RANK下的通道个数
#define RP_NUMBER 4

void RP_init(void);
void RP_Read_block(void);
uint16_t RP_Get_value(uint8_t RP_n);
#endif /* __RP_H_ */
