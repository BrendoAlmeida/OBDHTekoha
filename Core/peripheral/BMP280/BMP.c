/*
 * BMP.c
 *
 *  Created on: Jan 29, 2025
 *      Author: brend
 */

#include "BMP.h"

bool BMP_check(BMP *self){
    uint8_t reg = BMP280_ID_REG;
    uint8_t id;

    // Enviar o endereço do registrador de ID para leitura
    if (HAL_I2C_Master_Transmit(self->i2c, BMP280_ADDRESS, &reg, 1, HAL_MAX_DELAY) == HAL_OK) {
        // Ler o valor do registrador de ID
        if (HAL_I2C_Master_Receive(self->i2c, BMP280_ADDRESS, &id, 1, HAL_MAX_DELAY) == HAL_OK) {
            if (id == BMP280_ID_EXPECTED) {
                printf("BMP280 conectado e identificado corretamente.\n");
            } else {
                printf("BMP280 encontrado, mas ID inválido (0x%02X).\n", id);
            }
            self->connection = true;
            return true;
        } else {
            printf("Falha ao ler o registrador de ID do BMP280.\n");
        }
    } else {
        printf("BMP280 não encontrado no endereço 0x%02X.\n", BMP280_ADDRESS);
    }

    self->connection = false;
    return false;
}

BMP* BMP_init(BMP *self, I2C_HandleTypeDef *i2c, bool print){
	self->i2c = i2c;
	self->print = print;

	if (!BMP_check(self)){
		return self;
	}

    uint8_t config[2];

    // Configuração do registro de configuração (0xF5)
    config[0] = 0xF5;
    config[1] = 0xA0; // Tempo de espera de 1000ms, filtro em 4x
    HAL_I2C_Master_Transmit(self->i2c, BMP280_ADDRESS, config, 2, HAL_MAX_DELAY);

    HAL_Delay(100);

    // Configuração do registro de controle (0xF4)
    config[0] = 0xF4;
    config[1] = 0x27; // Modo normal, oversampling de temperatura e pressão em 1x
    HAL_I2C_Master_Transmit(self->i2c, BMP280_ADDRESS, config, 2, HAL_MAX_DELAY);

    HAL_Delay(100);

    readCalibrationData(self);

    return self;
}

float BMP_compensateTemperature(BMP *self, int32_t adc_T){
    int32_t var1, var2;
    var1 = ((((adc_T >> 3) - ((int32_t)self->dig_T1 << 1))) * ((int32_t)self->dig_T2)) >> 11;
    var2 = (((((adc_T >> 4) - ((int32_t)self->dig_T1)) * ((adc_T >> 4) - ((int32_t)self->dig_T1))) >> 12) *
           ((int32_t)self->dig_T3)) >> 14;
    self->t_fine = var1 + var2;

    return ((self->t_fine * 5 + 128) >> 8)/100.0; // Temperatura em °C * 100
}

float BMP_compensatePressure(BMP *self, int32_t adc_P){
    int64_t var1, var2, p;

    var1 = ((int64_t)self->t_fine) - 128000;
    var2 = var1 * var1 * (int64_t)self->dig_P6;
    var2 = var2 + ((var1 * (int64_t)self->dig_P5) << 17);
    var2 = var2 + (((int64_t)self->dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)self->dig_P3) >> 8) + ((var1 * (int64_t)self->dig_P2) << 12);
    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)self->dig_P1) >> 33;

    if (var1 == 0) {
        return 0;
    }

    p = 1048576 - adc_P;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)self->dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)self->dig_P8) * p) >> 19;

    p = ((p + var1 + var2) >> 8) + (((int64_t)self->dig_P7) << 4);

    return (p/256.0)/100;
}

BMP* BMP_interpretData(BMP *self){
    int32_t adc_T = ((self->RX_BMP_Buffer[3] << 12) | (self->RX_BMP_Buffer[4] << 4) | (self->RX_BMP_Buffer[5] >> 4));
    int32_t adc_P = ((self->RX_BMP_Buffer[0] << 12) | (self->RX_BMP_Buffer[1] << 4) | (self->RX_BMP_Buffer[2] >> 4));

    self->temperature = BMP_compensateTemperature(self, adc_T);
    self->pressure_hPa = BMP_compensatePressure(self, adc_P);

    if(self->print){
    	BMP_print(self);
    }

    return self;
}

BMP* BMP_print(BMP *self){
    printf("Temperatura: %.2f °C\n", self->temperature);
    printf("Pressão: %.2f hPa\n", self->pressure_hPa);

    return self;
}

BMP* readCalibrationData(BMP *self){
	if (!self->connection){
		printf("BMP não iniciado");
		return self;
	}

    uint8_t calibData[24];

    // Ler os 24 bytes de calibração começando do registro 0x88
    if (HAL_I2C_Mem_Read(self->i2c, BMP280_ADDRESS, 0x88, 1, calibData, 24, HAL_MAX_DELAY) == HAL_OK) {
        // Armazenar os coeficientes de temperatura
    	self->dig_T1 = (uint16_t)((calibData[1] << 8) | calibData[0]);
    	self->dig_T2 = (int16_t)((calibData[3] << 8) | calibData[2]);
    	self->dig_T3 = (int16_t)((calibData[5] << 8) | calibData[4]);

        // Armazenar os coeficientes de pressão
    	self->dig_P1 = (uint16_t)((calibData[7] << 8) | calibData[6]);
    	self->dig_P2 = (int16_t)((calibData[9] << 8) | calibData[8]);
    	self->dig_P3 = (int16_t)((calibData[11] << 8) | calibData[10]);
    	self->dig_P4 = (int16_t)((calibData[13] << 8) | calibData[12]);
    	self->dig_P5 = (int16_t)((calibData[15] << 8) | calibData[14]);
    	self->dig_P6 = (int16_t)((calibData[17] << 8) | calibData[16]);
    	self->dig_P7 = (int16_t)((calibData[19] << 8) | calibData[18]);
    	self->dig_P8 = (int16_t)((calibData[21] << 8) | calibData[20]);
    	self->dig_P9 = (int16_t)((calibData[23] << 8) | calibData[22]);
    } else {
        printf("Erro ao ler os dados de calibração!\n");
    }

    return self;
}

BMP* BMP_read(BMP *self){
    // Registro inicial para leitura (0xF7)
    if (HAL_I2C_Mem_Read(self->i2c, BMP280_ADDRESS, 0xF7, 1, self->RX_BMP_Buffer, 6, HAL_MAX_DELAY) == HAL_OK) {
        BMP_interpretData(self);
    } else {
        printf("Erro ao ler dados do BMP280.\n");
    }

    return self;
}
