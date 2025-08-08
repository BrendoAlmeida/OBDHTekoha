/*
 * ServoMotor.h
 *
 *  Created on: Feb 12, 2025
 *      Author: brend
 */

#ifndef PERIPHERAL_SERVOMOTOR_H_
#define PERIPHERAL_SERVOMOTOR_H_

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "stm32F4xx_hal.h"

typedef struct Servo {
	int AntenaFechada;
	int AntenaAberta;
	int posInit;
	TIM_HandleTypeDef *htim;
	uint32_t channel;
} Servo;

Servo* Servo_Init(Servo *self, TIM_HandleTypeDef *htim, uint32_t channel);
Servo* Servo_Move(Servo *self, int pulso);
Servo* Servo_AbreAntena(Servo *self);
Servo* Servo_FechaAntena(Servo *self);

#endif /* PERIPHERAL_SERVOMOTOR_H_ */
