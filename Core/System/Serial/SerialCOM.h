/*
 * SerialCOM.h
 *
 *  Created on: May 30, 2025
 *      Author: brend
 */

#ifndef SYSTEM_SERIAL_SERIALCOM_H_
#define SYSTEM_SERIAL_SERIALCOM_H_

#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include <string.h>

#define MAX_BASE64URL_LENGTH 256

typedef struct {
    UART_HandleTypeDef *huart;
    char base64url[MAX_BASE64URL_LENGTH];
    bool data_received;
} SerialCom;

void SerialCom_Init(SerialCom *com, UART_HandleTypeDef *huart);
bool SerialCom_SendReadyAndReceive(SerialCom *com, uint32_t timeout);
bool SerialCom_WaitForResponse(SerialCom *com, uint32_t timeout);
void SerialCom_callback(SerialCom *com);

#endif /* SYSTEM_SERIAL_SERIALCOM_H_ */
