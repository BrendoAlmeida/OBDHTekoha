/*
 * ICM.c
 *
 *  Created on: Jan 29, 2025
 *      Author: brend
 */

#include <ICM20948/ICM.h>

ICM* ICM20948_WriteReg(ICM *self, uint8_t reg, uint8_t value) {
	HAL_I2C_Mem_Write(self->i2c, ICM20948_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &value, 1, HAL_MAX_DELAY);
	return self;
}

uint8_t ICM20948_ReadReg(ICM *self, uint8_t reg) {
	uint8_t value = 0;
	HAL_I2C_Mem_Read(self->i2c, ICM20948_ADDR, reg, I2C_MEMADD_SIZE_8BIT, &value, 1, HAL_MAX_DELAY);
	return value;
}

ICM* ICM20948_Init(ICM *self, I2C_HandleTypeDef *i2c, bool print) {
	self->i2c = i2c;
	self->print = print;

    uint8_t who_am_i = ICM20948_ReadReg(self, REG_WHO_AM_I);
    if (who_am_i != 0xEA) {
        printf("Erro: Sensor não detectado (WHO_AM_I = 0x%02X)\n", who_am_i);
        return self;
    }

    // Configurar o sensor (sair do modo de suspensão)
    ICM20948_WriteReg(self, REG_PWR_MGMT_1, 0x01);
    HAL_Delay(100);

    // RESET INT
    ICM20948_WriteReg(self, REG_INT_PIN_CFG, 0x00);
    HAL_Delay(100);

    // Configurar o pino de interrupção como ativo-alto e modo "latch" (retém o estado até leitura)
    ICM20948_WriteReg(self, REG_INT_PIN_CFG, 0x10);
    HAL_Delay(100);

    // Habilitar a interrupção de dados prontos
    ICM20948_WriteReg(self, REG_INT_ENABLE, 0x01);
    HAL_Delay(100);

    if (self->print){
        printf("ICM20948 inicializado com sucesso.\n");
    }

	return self;
}

ICM* ICM20948_ReadMulti(ICM *self, uint8_t reg, uint8_t *buffer, uint16_t length) {
    HAL_I2C_Mem_Read(self->i2c, ICM20948_ADDR, reg, I2C_MEMADD_SIZE_8BIT, buffer, length, HAL_MAX_DELAY);

    return self;
}


ICM* ICM20948_ReadAccel(ICM *self) {
    uint8_t buffer[6];
    ICM20948_ReadMulti(self, REG_ACCEL_XOUT_H, buffer, 6);
    self->ax = (int16_t)(buffer[0] << 8 | buffer[1]);
    self->ay = (int16_t)(buffer[2] << 8 | buffer[3]);
    self->az = (int16_t)(buffer[4] << 8 | buffer[5]);

    return self;
}

ICM* ICM20948_ReadGyro(ICM *self){
    uint8_t buffer[6];
    ICM20948_ReadMulti(self, REG_GYRO_XOUT_H, buffer, 6);
    self->gx = (int16_t)(buffer[0] << 8 | buffer[1]);
    self->gy = (int16_t)(buffer[2] << 8 | buffer[3]);
    self->gz = (int16_t)(buffer[4] << 8 | buffer[5]);

    return self;
}

ICM* ICM20948_ReadData(ICM *self){
    ICM20948_ReadAccel(self);
    ICM20948_ReadGyro(self);

    if (self->print){
    	ICM20948_Print(self);
    }

    return self;
}

ICM* ICM20948_ReadDataIntPin(ICM *self, uint16_t intPin){
	if(!self->intPin && self->GPIO_intPin == intPin){
		return self;
	}

	ICM20948_ReadData(self);

	return self;
}

ICM* ICM20948_Print(ICM *self){
    printf("Accel: X=%d Y=%d Z=%d\n", self->ax, self->ay, self->az);
    printf("Gyro: X=%d Y=%d Z=%d\n", self->gx, self->gy, self->gz);
    printf("------------------------------\n");

    return self;
}

ICM* ICM20948_SetIntPin(ICM *self, uint16_t pin){
	self->GPIO_intPin = pin;
	self->intPin = true;

	return self;
}
