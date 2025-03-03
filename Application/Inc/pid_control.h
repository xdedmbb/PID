/*
 * delay.h
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#ifndef __PID_CONTROL_H_
#define __PID_CONTROL_H_

#include "main.h"

void pid_contorl_init(void);
void RP_Read_And_filter_RUN(void);
void pid_control(void);

#endif /* __PID_CONTROL_H_ */
