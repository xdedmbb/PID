/*
 * motor.h
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#ifndef __motor_H_
#define __motor_H_

#include "main.h"

#define PWM_CAN_NOT_MOVE 5

void Motor_init(void);
void Motor_set_PWM(int pwm);

#endif /* __MOTOR_H_ */
