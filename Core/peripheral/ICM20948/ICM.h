/*
 * ICM.h
 *
 *  Created on: Jan 29, 2025
 *      Author: brend
 */

#ifndef PERIPHERAL_ICM20948_ICM_H_
#define PERIPHERAL_ICM20948_ICM_H_

#include <stdint.h>
#include <stdio.h>
#include "stm32F4xx_hal.h"
#include <stdbool.h>

#define ICM20948_ADDR          0x68 << 1
#define REG_WHO_AM_I           0x00
#define REG_PWR_MGMT_1         0x06      // Registro de gerenciamento de energia
#define REG_INT_ENABLE         0x11      // Registro de habilitação de interrupções
#define REG_INT_PIN_CFG        0x0F      // Configuração do pino de interrupção
#define REG_ACCEL_XOUT_H       0x2D      // Registrador do eixo X do acelerômetro
#define REG_GYRO_XOUT_H        0x33      // Registrador do eixo X do giroscópio

typedef struct{
	int16_t x_accel;
	int16_t y_accel;
	int16_t z_accel;
	int16_t x_gyro;
	int16_t y_gyro;
	int16_t z_gyro;
}ICM20948_Data;

typedef enum{
	_gyro_250dps,
	_gyro_500dps,
	_gyro_1000dps,
	_gyro_2000dps
}gyro_range;

typedef enum{
	_accel_2g,
	_accel_4g,
	_accel_8g,
	_accel_16g
} accel_range;

typedef enum{
	_b0 = 0,
	_b1 = 1 << 4,
	_b2 = 2 << 4,
	_b4 = 3 << 4
} user_bank;

typedef struct ICM {
	I2C_HandleTypeDef *i2c;
	int16_t ax, ay, az;
	int16_t gx, gy, gz;

	uint16_t GPIO_intPin;
	bool intPin;

	bool print;
} ICM;

ICM* ICM20948_Init(ICM *self, I2C_HandleTypeDef *i2c, bool print);

ICM* ICM20948_SetIntPin(ICM *self, uint16_t pin);

ICM* ICM20948_WriteReg(ICM *self, uint8_t reg, uint8_t value);

uint8_t ICM20948_ReadReg(ICM *self, uint8_t reg);

ICM* ICM20948_ReadMulti(ICM *self, uint8_t reg, uint8_t *buffer, uint16_t length);

ICM* ICM20948_ReadAccel(ICM *self);

ICM* ICM20948_ReadGyro(ICM *self);

ICM* ICM20948_Print(ICM *self);

ICM* ICM20948_ReadData(ICM *self);

ICM* ICM20948_ReadDataIntPin(ICM *self, uint16_t intPin);

#endif /* PERIPHERAL_ICM20948_ICM_H_ */
