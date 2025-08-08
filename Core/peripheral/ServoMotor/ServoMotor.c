/*
 * ServoMotor.cpp
 *
 *  Created on: Feb 12, 2025
 *      Author: brend
 */

#include "ServoMotor.h"

Servo* Servo_Move(Servo *self, int pulso){
	if(self == NULL || pulso == NULL)
		return NULL;

	__HAL_TIM_SET_COMPARE(self->htim, self->channel, pulso);

	return self;
}

Servo* Servo_AbreAntena(Servo *self){
	if(self == NULL)
		return NULL;

	Servo_Move(self, self->AntenaAberta);
	return self;
}

Servo* Servo_FechaAntena(Servo *self){
	if(self == NULL)
		return NULL;

	Servo_Move(self, self->AntenaFechada);
	return self;
}

Servo* Servo_Init(Servo *self, TIM_HandleTypeDef *htim, uint32_t channel){
	self->AntenaFechada = 600;
	self->AntenaAberta = 1600;
	self->channel = channel;
	self->htim = htim;
	self->posInit = self->AntenaFechada;

	HAL_TIM_PWM_Start(htim, channel);

	Servo_Move(self, self->posInit);

	return self;
}
