/*
 * Gps.h
 *
 *  Created on: Jan 28, 2025
 *      Author: brend
 */

#ifndef PERIPHERAL_GPS_GPS_H_
#define PERIPHERAL_GPS_GPS_H_

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "stm32F4xx_hal.h"

#define GPS_BUFFER_SIZE 256

typedef struct {
    char time[11];        // Horário UTC (hhmmss.sss)
    char latitude[15];    // Latitude (ddmm.mmmm)
    char lat_dir[2];      // Direção da latitude (N/S)
    char longitude[15];   // Longitude (dddmm.mmmm)
    char lon_dir[2];      // Direção da longitude (E/W)
    int fix_quality;      // Qualidade do fix (0 = nenhum, 1 = GPS, 2 = DGPS)
    int num_satellites;   // Número de satélites conectados
    float hdop;           // Precisão horizontal
    float altitude;       // Altitude acima do nível do mar (em metros)
    char alt_unit[2];     // Unidade da altitude (normalmente "M")
} GPSData;

typedef struct Gps {
	GPSData data;
	char gpsBuffer[GPS_BUFFER_SIZE]; // Buffer para armazenar dados do GPS
	char gpsLine[GPS_BUFFER_SIZE];   // Buffer para armazenar uma linha completa (NMEA)
	UART_HandleTypeDef *huart;

	bool print;
} Gps;

Gps* GPS_ProcessData(Gps *self);
Gps* GPS_PrintData(Gps *self);
void GPS_Callback(Gps *self, UART_HandleTypeDef *huart);
Gps* GPS_init(Gps *self, UART_HandleTypeDef *huart, bool print);
void GPS_formatTime(char *time);
double GPS_convertToDecimal(char *value, char *direction);

#endif /* PERIPHERAL_GPS_GPS_H_ */
