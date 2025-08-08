/*
 * Telimetry.c
 *
 *  Created on: Feb 19, 2025
 *      Author: brend
 */

#include "Telemetry.h"

#define M0_GPIO_Port GPIOC
#define M0_Pin GPIO_PIN_0
#define M1_GPIO_Port GPIOC
#define M1_Pin GPIO_PIN_1
#define AUX_GPIO_Port GPIOC
#define AUX_Pin GPIO_PIN_2
// TODO Definir os pinos


LoRa* LoRa_start(UART_HandleTypeDef *huart2){
	LoRa *lora = LoRa_init(huart2,
	                      M0_GPIO_Port, M0_Pin,
	                      M1_GPIO_Port, M1_Pin,
	                      AUX_GPIO_Port, AUX_Pin);
	if (lora == NULL) {
	    // TODO Tratar erro de inicialização
	}

	LoRaConfig config = {
	    .HEAD = 0xC0,
	    .ADDH = 0x00,
	    .ADDL = 0x0A,       // Endereço local
	    .SPED = 0x18,       // 9600 bps, 8N1, 2.4kbps no ar
	    .CHAN = 0x1A,       // Canal 26 (927.5MHz - mesma frequência do ESP32)
	    .OPTION = 0x44      // Transparent mode, pull-up, WOR 2000ms
	};

	if (!LoRa_config(lora, &config)) {
	    // TODO Tratar erro de configuração
	}

	return lora;
}

Telemetry* Telemetry_init(Telemetry* self, UART_HandleTypeDef *huart2){
	static MapFunc map[] = {
		{"Servo_AbreAntena", NULL, Servo_AbreAntena},
		{"Servo_FechaAntena", NULL, Servo_FechaAntena},
		{"Servo_Move", Servo_Move, NULL},
		{NULL, NULL}
	};

	self->MapFunc = map;
	self->BMP = NULL;
	self->GPS = NULL;
	self->ICM = NULL;
	self->Servo = NULL;
	self->Lora = LoRa_start(huart2);

	return self;
}

Telemetry* Telemetry_parse(Telemetry *self, char* data){
    /*data =
        "{"
        "\"func\": {"
            "\"Servo_AbreAntena\": \"\","
            "\"Servo_Move\": 600"
        "}"
        "}";
        */

    cJSON *json = cJSON_Parse(data);


   // Trata funções
    cJSON *func = cJSON_GetObjectItem(json, "func");
    if (func != NULL && cJSON_IsObject(func)) {
    	cJSON *item = NULL;
    	cJSON_ArrayForEach(item, func) {
    		Telemetry_receiveFunc(self, item);

			if (item->type == cJSON_String) {
				printf("Chave: %s, Valor: %s\n", item->string, item->valuestring);
			} else {
				printf("Chave: %s, Tipo não suportado: %d\n", item->string, item->type);
			}
		}
    } else {
        printf("Campo 'func' nao encontrado ou invalido.\n");
    }

    cJSON_Delete(json);

    return self;
}

Telemetry* Telemetry_receiveFunc(Telemetry *self, cJSON* data){
	char *func = strtok(strdup(data->string), "_");

	auto *obj;

	if(func == NULL){
		return self;
	}

    for (int i = 0; self->MapFunc[i].nome != NULL; i++) {
        if (strcmp(self->MapFunc[i].nome, data->string) == 0) {
			if(strcmp(func, "Servo") == 0)
				obj = self->Servo;

			if(data->valueint != NULL){

				return;
			}

			self->MapFunc[i].func(obj);
			break;
        }
    }

    return self;
}

Telemetry* Telemetry_setBMP(Telemetry* self, BMP* bmp){
	self->BMP = bmp;
	return self;
}

Telemetry* Telemetry_setGPS(Telemetry* self, Gps* gps){
	self->GPS = gps;
	return self;
}

Telemetry* Telemetry_setICM(Telemetry* self, ICM* icm){
	self->ICM = icm;
	return self;
}

Telemetry* Telemetry_setLoRa(Telemetry* self, LoRa* lora){
	self->Lora = lora;
	return self;
}

Telemetry* Telemetry_setServo(Telemetry* self, Servo* servo){
	self->Servo = servo;
	return self;
}

Telemetry* Telemetry_send(Telemetry* self, uint8_t* data){
	if (self->Lora == NULL || !Telemetry_Ready(self))
		return self;

	if (LoRa_SendData(self->Lora, data, strlen((char*)data))){
		printf("Texto: %s\n", (char*)data);
		return self;
	}

	printf("Erro ao enviar!! \n");
	return self;
}

Telemetry* Telemetry_receive(Telemetry* self){
	LoRaPacket *pacote =  LoRa_receive(self->Lora);

	if(pacote->data == NULL)
		return;

	Telemetry_parse(self, pacote->data);

	return self;
}

Telemetry* Telemetry_startListening(Telemetry* self){
	if (self->Lora == NULL)
		return self;

	LoRa_Start_Listening(self->Lora);
	return self;
}

Telemetry* Telemetry_stopListening(Telemetry *self){
	if (self->Lora == NULL)
		return;

	LoRa_Stop_Listening(self->Lora);
}

Telemetry* Telemetry_callback(Telemetry *self, UART_HandleTypeDef *huart2){
	if (self->Lora == NULL)
		return self;

	if(self->Lora->huart == huart2)
		LoRa_callback(self->Lora);

	return self;
}

bool Telemetry_Ready(Telemetry* self){
	if (self->Lora == NULL)
		return 0;

	return LoRa_Ready(self->Lora);
}
