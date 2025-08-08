/*
 * Telemetry.h
 *
 *  Created on: Feb 19, 2025
 *      Author: brend
 */

#ifndef SYSTEM_TELEMETRY_H_
#define SYSTEM_TELEMETRY_H_

#include <stdint.h>
#include <stdio.h>
#include "stm32F4xx_hal.h"
#include <stdbool.h>
#include "LoRa/LoRa.h"
#include "cJSON/cJSON.h"

//peripherals include
#include "BMP280/BMP.h"
#include "GPS/GPS.h"
#include "ICM20948/ICM.h"
#include "LoRa/LoRa.h"
#include "ServoMotor/ServoMotor.h"

typedef void (*FuncaoINTPtr)(void*, int);
typedef void (*FuncaoPtr)(void*);
typedef struct {
    const char *nome;
    FuncaoINTPtr funcInt;
    FuncaoPtr func;
} MapFunc;

typedef struct Telemetry {
	char* data;
	LoRa *Lora;
	MapFunc *MapFunc;

	//objetos para executar as funções
	BMP *BMP;
	Gps *GPS;
	ICM *ICM;
	Servo *Servo;
}Telemetry;

Telemetry* Telemetry_init(Telemetry* self, UART_HandleTypeDef *huart2);
LoRa* LoRa_start(UART_HandleTypeDef *huart2);

Telemetry* Telemetry_setBMP(Telemetry* self, BMP* bmp);
Telemetry* Telemetry_setGPS(Telemetry* self, Gps* gps);
Telemetry* Telemetry_setICM(Telemetry* self, ICM* icm);
Telemetry* Telemetry_setLoRa(Telemetry* self, LoRa* lora);
Telemetry* Telemetry_setServo(Telemetry* self, Servo* servo);

Telemetry* Telemetry_parse(Telemetry *self, char* data);
Telemetry* Telemetry_receiveFunc(Telemetry* self, cJSON* data);

Telemetry* Telemetry_send(Telemetry* self, uint8_t* data);
Telemetry* Telemetry_receive(Telemetry* self);

Telemetry* Telemetry_startListening(Telemetry* self);
Telemetry* Telemetry_stopListening(Telemetry *self);
Telemetry* Telemetry_callback(Telemetry *self, UART_HandleTypeDef *huart2);

bool Telemetry_Ready(Telemetry* self);

#endif /* SYSTEM_TELEMETRY_H_ */
