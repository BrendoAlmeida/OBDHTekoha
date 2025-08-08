/*
 * BMP.h
 *
 *  Created on: Jan 29, 2025
 *      Author: brend
 */

#ifndef PERIPHERAL_BMP_H_
#define PERIPHERAL_BMP_H_

#include <stdint.h>
#include <stdio.h>
#include "stm32F4xx_hal.h"
#include <stdbool.h>

#define BMP280_ADDRESS 0x76 << 1
#define BMP280_ID_REG 0xD0
#define BMP280_ID_EXPECTED 0x58

typedef struct BMP {
	// correções para temp e pressão
	uint16_t dig_T1;
	int16_t dig_T2, dig_T3;
	int32_t t_fine;
	uint16_t dig_P1;
	int16_t dig_P2, dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9;

	uint8_t RX_BMP_Buffer[6];

	I2C_HandleTypeDef *i2c;

	float temperature;
	float pressure_hPa;

	bool connection;
	bool print;
} BMP;

BMP* BMP_init(BMP *self, I2C_HandleTypeDef *i2c, bool print);
BMP* BMP_read(BMP *self);
BMP* readCalibrationData(BMP *self);

bool BMP_check(BMP *self);
float BMP_compensateTemperature(BMP *self, int32_t adc_T);
float BMP_compensatePressure(BMP *self, int32_t adc_P);
BMP* BMP_interpretData(BMP *self);
BMP* BMP_print(BMP *self);

#endif /* PERIPHERAL_BMP_H_ */
