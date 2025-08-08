/*
 * LoRa.c
 *
 *  Created on: Feb 19, 2025
 *      Author: brend
 */

#include "lora.h"
#include <string.h>

#define LORA_TIMEOUT 1000

#define LORA_MODE_NORMAL 0
#define LORA_MODE_WAKE_UP 1
#define LORA_MODE_POWER_SAVING 2
#define LORA_MODE_SLEEP 3
#define LORA_MODE_CONFIG 7

#define LORA_CMD_CFG 0xC0
#define LORA_CMD_CFG_PWRD 0xC2
#define LORA_CMD_CFG_READ 0xC1
#define LORA_CMD_CFG_WRITE 0xC0

#define LORA_CONFIG_SIZE 6

LoRa* LoRa_init(UART_HandleTypeDef *huart,
                GPIO_TypeDef *M0_port, uint16_t M0_pin,
                GPIO_TypeDef *M1_port, uint16_t M1_pin,
                GPIO_TypeDef *AUX_port, uint16_t AUX_pin) {
    static LoRa lora;

    lora.huart = huart;
    lora.M0_port = M0_port;
    lora.M0_pin = M0_pin;
    lora.M1_port = M1_port;
    lora.M1_pin = M1_pin;
    lora.AUX_port = AUX_port;
    lora.AUX_pin = AUX_pin;
    lora.initialized = false;

    lora.config.HEAD = 0xC0;     // Cabeçalho fixo
    lora.config.ADDH = 0x00;     // Endereço alto
    lora.config.ADDL = 0x00;     // Endereço baixo
    lora.config.SPED = 0xC2;
    lora.config.CHAN = 0x4D;
    lora.config.OPTION = 0x47;   // 0b01000111 - FEC habilitado, potência 21 dBm (últimos 2 bits = 11)

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = lora.M0_pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(lora.M0_port, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = lora.M1_pin;
    HAL_GPIO_Init(lora.M1_port, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = lora.AUX_pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(lora.AUX_port, &GPIO_InitStruct);

    if (!LoRa_setMode(&lora, LORA_MODE_NORMAL)) {
        return NULL;
    }

    if (!LoRa_waitAUXHigh(&lora, LORA_TIMEOUT)) {
        return NULL;
    }

    if (!LoRa_config(&lora, &lora.config)) {
        return NULL;
    }

    lora.initialized = true;

    return &lora;
}

bool LoRa_setMode(LoRa *lora, uint8_t mode) {
    if (lora == NULL) return false;

    switch(mode) {
        case LORA_MODE_NORMAL:
            HAL_GPIO_WritePin(lora->M0_port, lora->M0_pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(lora->M1_port, lora->M1_pin, GPIO_PIN_RESET);
            break;
        case LORA_MODE_WAKE_UP:
            HAL_GPIO_WritePin(lora->M0_port, lora->M0_pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(lora->M1_port, lora->M1_pin, GPIO_PIN_SET);
            break;
        case LORA_MODE_POWER_SAVING:
            HAL_GPIO_WritePin(lora->M0_port, lora->M0_pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(lora->M1_port, lora->M1_pin, GPIO_PIN_RESET);
            break;
        case LORA_MODE_SLEEP:
            HAL_GPIO_WritePin(lora->M0_port, lora->M0_pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(lora->M1_port, lora->M1_pin, GPIO_PIN_SET);
            break;
        case LORA_MODE_CONFIG:
            HAL_GPIO_WritePin(lora->M0_port, lora->M0_pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(lora->M1_port, lora->M1_pin, GPIO_PIN_RESET);
            break;
        default:
            return false;
    }

    HAL_Delay(50);

    return true;
}

bool LoRa_waitAUXHigh(LoRa *lora, uint32_t timeout) {
    if (lora == NULL) return false;

    uint32_t start = HAL_GetTick();
    while (HAL_GPIO_ReadPin(lora->AUX_port, lora->AUX_pin) == GPIO_PIN_RESET) {
        if (HAL_GetTick() - start > timeout) {
            return false;
        }
    }
    return true;
}

bool LoRa_config(LoRa *lora, LoRaConfig *config) {
    if (lora == NULL || config == NULL) return false;

    if (!LoRa_setMode(lora, LORA_MODE_CONFIG)) {
        return false;
    }

    if (!LoRa_waitAUXHigh(lora, LORA_TIMEOUT)) {
        return false;
    }

    uint8_t cmd[6] = {
        config->HEAD,
        config->ADDH,
        config->ADDL,
        config->SPED,
        config->CHAN,
        config->OPTION
    };

    HAL_StatusTypeDef status = HAL_UART_Transmit(lora->huart, cmd, sizeof(cmd), LORA_TIMEOUT);
    if (status != HAL_OK) {
        LoRa_setMode(lora, LORA_MODE_NORMAL);
        return false;
    }

    HAL_Delay(50);

    if (!LoRa_setMode(lora, LORA_MODE_NORMAL)) {
        return false;
    }

    if (!LoRa_waitAUXHigh(lora, LORA_TIMEOUT)) {
        return false;
    }

    memcpy(&lora->config, config, sizeof(LoRaConfig));

    return true;
}

bool LoRa_readConfig(LoRa *lora, LoRaConfig *config) {
    if (lora == NULL || config == NULL) return false;

    if (!LoRa_setMode(lora, LORA_MODE_CONFIG)) {
        return false;
    }

    if (!LoRa_waitAUXHigh(lora, LORA_TIMEOUT)) {
        return false;
    }

    uint8_t cmd = LORA_CMD_CFG_READ;
    HAL_StatusTypeDef status = HAL_UART_Transmit(lora->huart, &cmd, 1, LORA_TIMEOUT);
    if (status != HAL_OK) {
        LoRa_setMode(lora, LORA_MODE_NORMAL);
        return false;
    }

    uint8_t response[LORA_CONFIG_SIZE];
    status = HAL_UART_Receive(lora->huart, response, sizeof(response), LORA_TIMEOUT);
    if (status != HAL_OK) {
        LoRa_setMode(lora, LORA_MODE_NORMAL);
        return false;
    }

    if (!LoRa_setMode(lora, LORA_MODE_NORMAL)) {
        return false;
    }

    if (!LoRa_waitAUXHigh(lora, LORA_TIMEOUT)) {
        return false;
    }

    config->HEAD = response[0];
    config->ADDH = response[1];
    config->ADDL = response[2];
    config->SPED = response[3];
    config->CHAN = response[4];
    config->OPTION = response[5];

    return true;
}

bool LoRa_saveConfig(LoRa *lora) {
    if (lora == NULL) return false;

    if (!LoRa_setMode(lora, LORA_MODE_CONFIG)) {
        return false;
    }

    if (!LoRa_waitAUXHigh(lora, LORA_TIMEOUT)) {
        return false;
    }

    uint8_t cmd[6] = {
        LORA_CMD_CFG_PWRD,
        lora->config.ADDH,
        lora->config.ADDL,
        lora->config.SPED,
        lora->config.CHAN,
        lora->config.OPTION
    };

    HAL_StatusTypeDef status = HAL_UART_Transmit(lora->huart, cmd, sizeof(cmd), LORA_TIMEOUT);
    if (status != HAL_OK) {
        LoRa_setMode(lora, LORA_MODE_NORMAL);
        return false;
    }

    HAL_Delay(100);

    if (!LoRa_setMode(lora, LORA_MODE_NORMAL)) {
        return false;
    }

    if (!LoRa_waitAUXHigh(lora, LORA_TIMEOUT)) {
        return false;
    }

    return true;
}

bool LoRa_send(LoRa *lora, uint8_t *data, uint16_t data_size) {
    if (data == NULL || data_size == 0) return false;

    if (HAL_GPIO_ReadPin(lora->AUX_port, lora->AUX_pin) != GPIO_PIN_SET) {
        return false;
    }

    HAL_StatusTypeDef status = HAL_UART_Transmit(lora->huart, data, data_size, LORA_TIMEOUT);
    return (status == HAL_OK);
}

LoRaPacket* LoRa_receive(LoRa *self) {
    LoRaPacket* packet = {0};

    if (self == NULL) {
        packet->status = LORA_ERROR_NULL_PTR;
        return packet;
    }

    // Check if data is available
    if (__HAL_UART_GET_FLAG(self->huart, UART_FLAG_RXNE) == RESET) {
        packet->status = LORA_NO_DATA;
        return packet;
    }

    uint8_t raw_buffer[LORA_MAX_PACKET_SIZE];
    uint16_t bytes_received = 0;

    HAL_StatusTypeDef status = HAL_UART_Receive(self->huart, raw_buffer, LORA_MAX_PACKET_SIZE, 10);

    if (status == HAL_OK || status == HAL_TIMEOUT) {
        bytes_received = self->huart->RxXferSize - self->huart->RxXferCount;

        if (bytes_received >= sizeof(LoRaPacket)) {
            memcpy(&packet, raw_buffer, sizeof(LoRaPacket));
            packet->status = LORA_OK;
        } else {
            packet->status = LORA_INCOMPLETE_DATA;
        }
    } else {
        packet->status = LORA_RECEIVE_ERROR;
    }

    return packet;
}

void LoRa_Start_Listening(LoRa *self) {
    if (self == NULL) return;

    receiver.rx_state = LORA_RX_READY;
    receiver.rx_index = 0;
    memset(&receiver.packet, 0, sizeof(LoRaPacket));

    HAL_UART_Receive_IT(self->huart, &receiver.raw_buffer[receiver.rx_index], 1);
}

void LoRa_callback(LoRa *self) {
	if (receiver.rx_index < LORA_MAX_PACKET_SIZE - 1) {
		receiver.rx_index++;

		if (receiver.raw_buffer[receiver.rx_index - 1] == '\n' ||
			receiver.rx_index >= sizeof(LoRaPacket)) {
			receiver.rx_state = LORA_RX_COMPLETE;
			memcpy(&receiver.packet, receiver.raw_buffer, sizeof(LoRaPacket));
			receiver.packet.length = receiver.rx_index;
		} else {
			HAL_UART_Receive_IT(self->huart, &receiver.raw_buffer[receiver.rx_index], 1);
		}
	} else {
		receiver.rx_state = LORA_RX_ERROR;
	}
}

void LoRa_Stop_Listening(LoRa *self) {
    HAL_UART_AbortReceive_IT(self->huart);
    receiver.rx_state = LORA_RX_READY;
}

bool LoRa_Ready(LoRa* self) {
	LoRa_selfTest(self);

    bool estado = HAL_GPIO_ReadPin(self->AUX_port, self->AUX_pin);
    printf("[DEBUG] AUX: %d\n", estado);  // Adicione log temporário
    return estado;
}

void LoRa_selfTest(LoRa *lora) {
    printf("\n=== TESTE LORA ===\n");

    // 1. Teste AUX
    printf("AUX: %d\n", HAL_GPIO_ReadPin(lora->AUX_port, lora->AUX_pin));

    // 2. Teste Modos
    for(uint8_t mode = 0; mode <= 3; mode++) {
        LoRa_setMode(lora, mode);
        printf("Modo %d - AUX: %d\n", mode, HAL_GPIO_ReadPin(lora->AUX_port, lora->AUX_pin));
        HAL_Delay(100);
    }

    // 3. Volta ao normal
    LoRa_setMode(lora, LORA_MODE_NORMAL);
    printf("Modo Normal - AUX: %d\n", HAL_GPIO_ReadPin(lora->AUX_port, lora->AUX_pin));
    HAL_Delay(50);
}

bool LoRa_SendData(LoRa *lora, uint8_t* data, uint16_t length) {
    if (lora == NULL || data == NULL || length == 0) {
        return false;
    }

    uint8_t packet[256];

    if (length > 252) {  // 256 - 4 bytes de cabeçalho
        return false;
    }

    packet[0] = 0xFF;       // Endereço de destino (broadcast)
    packet[1] = lora->config.ADDL;  // Endereço do remetente (usando ADDL da configuração)
    packet[2] = 0x00;       // Contador de mensagem (pode ser incrementado se necessário)
    packet[3] = length;     // Tamanho do payload

    memcpy(&packet[4], data, length);

    return LoRa_send(lora, packet, length + 4);
}
