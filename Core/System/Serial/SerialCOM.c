/*
 * SerialCOM.c
 *
 *  Created on: May 30, 2025
 *      Author: brend
 */

#include <Serial/SerialCOM.h>

static uint8_t rx_buffer[MAX_BASE64URL_LENGTH];
static uint16_t rx_index = 0;

void SerialCom_Init(SerialCom *com, UART_HandleTypeDef *huart) {
    com->huart = huart;
    com->base64url[0] = '\0';
    com->data_received = false;

    HAL_UART_Receive_IT(com->huart, &rx_buffer[rx_index], 1);
}

bool SerialCom_SendReadyAndReceive(SerialCom *com, uint32_t timeout) {
    if (com == NULL || com->huart == NULL) return false;

    const char *ready_msg = "pronto\r\n";
    HAL_StatusTypeDef status = HAL_UART_Transmit(com->huart, (uint8_t*)ready_msg, strlen(ready_msg), timeout);
    if (status != HAL_OK) {
        return false;
    }

    return SerialCom_WaitForResponse(com, timeout);
}

bool SerialCom_WaitForResponse(SerialCom *com, uint32_t timeout) {
    uint32_t start_time = HAL_GetTick();

    rx_index = 0;
    memset(rx_buffer, 0, sizeof(rx_buffer));
    com->data_received = false;

    HAL_UART_Receive_IT(com->huart, &rx_buffer[rx_index], 1);

    while (!com->data_received) {
        if (HAL_GetTick() - start_time > timeout) {
            return false; // Timeout
        }
    }

    strncpy(com->base64url, (char*)rx_buffer, MAX_BASE64URL_LENGTH - 1);
    com->base64url[MAX_BASE64URL_LENGTH - 1] = '\0';

    return true;
}

void SerialCom_callback(SerialCom *com) {
    if (com == NULL) return;

    if (rx_buffer[rx_index] == '\n' || rx_buffer[rx_index] == '\r' ||
        rx_index >= MAX_BASE64URL_LENGTH - 1) {
        com->data_received = true;
        rx_buffer[rx_index] = '\0';
    } else {
        rx_index++;
        HAL_UART_Receive_IT(com->huart, &rx_buffer[rx_index], 1);
    }
}
