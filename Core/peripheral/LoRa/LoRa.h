/*
 * LoRa.h
 *
 *  Created on: Feb 19, 2025
 *      Author: brend
 */

#ifndef PERIPHERAL_LORA_LORA_H_
#define PERIPHERAL_LORA_LORA_H_

#include <stdint.h>
#include <stdio.h>
#include "stm32f4xx_hal.h"
#include <stdbool.h>

#define LORA_MAX_PACKET_SIZE 256

typedef struct {
    uint8_t HEAD;           // Cabeçalho de configuração (fixo 0xC0 ou 0xC2)
    uint8_t ADDH;           // Endereço alto
    uint8_t ADDL;           // Endereço baixo
    uint8_t SPED;           // Configuração de velocidade e protocolo
    uint8_t CHAN;           // Canal de comunicação
    uint8_t OPTION;         // Opções de funcionamento
} LoRaConfig;

typedef enum {
    LORA_OK,
    LORA_NO_DATA,
    LORA_INCOMPLETE_DATA,
    LORA_RECEIVE_ERROR,
    LORA_ERROR_NULL_PTR
} LoRaStatus;

typedef struct {
    uint8_t HEAD;       // Header (0xC0 for write)
    uint8_t ADDH;       // High address
    uint8_t ADDL;       // Low address
    uint8_t CHAN;       // RF channel
    uint8_t data[240];  // Payload data
    uint16_t length;    // Actual data length
    LoRaStatus status;  // Reception status
} LoRaPacket;

// Estados do receptor
typedef enum {
    LORA_RX_READY,      // Pronto para receber
    LORA_RX_RECEIVING,  // Recebendo dados
    LORA_RX_COMPLETE,   // Pacote recebido com sucesso
    LORA_RX_ERROR       // Erro na recepção
} LoRaRxState;

// Estrutura do pacote + controle
typedef struct {
    LoRaPacket packet;
    LoRaRxState rx_state;   // Estado atual
    uint8_t raw_buffer[LORA_MAX_PACKET_SIZE]; // Buffer bruto
    uint16_t rx_index;      // Índice de recebimento
} LoRaReceiver;

typedef struct {
    UART_HandleTypeDef *huart;
    GPIO_TypeDef *M0_port;
    uint16_t M0_pin;
    GPIO_TypeDef *M1_port;
    uint16_t M1_pin;
    GPIO_TypeDef *AUX_port;
    uint16_t AUX_pin;
    LoRaConfig config;
    bool initialized;
} LoRa;
static LoRaReceiver receiver;

LoRa* LoRa_init(UART_HandleTypeDef *huart,
                GPIO_TypeDef *M0_port, uint16_t M0_pin,
                GPIO_TypeDef *M1_port, uint16_t M1_pin,
                GPIO_TypeDef *AUX_port, uint16_t AUX_pin);

LoRaPacket* LoRa_receive(LoRa *self);
void LoRa_Start_Listening(LoRa *self);
void LoRa_Stop_Listening(LoRa *self);
void LoRa_callback(LoRa *self);
bool LoRa_send(LoRa *lora, uint8_t *data, uint16_t data_size);
bool LoRa_config(LoRa *lora, LoRaConfig *config);
bool LoRa_waitAUXHigh(LoRa *lora, uint32_t timeout);
bool LoRa_setMode(LoRa *lora, uint8_t mode);
bool LoRa_readConfig(LoRa *lora, LoRaConfig *config);
bool LoRa_saveConfig(LoRa *lora);
bool LoRa_Ready(LoRa* self);
void LoRa_selfTest(LoRa *lora);
bool LoRa_SendData(LoRa *lora, uint8_t* data, uint16_t length);
#endif /* PERIPHERAL_LORA_LORA_H_ */
