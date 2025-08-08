/*
 * Gps.cpp
 *
 *  Created on: Jan 28, 2025
 *      Author: brend
 */

#include "Gps.h"

Gps* GPS_ProcessData(Gps *self) {
    char *line = self->gpsLine;
    if (strncmp(line, "$GPGGA", 6) != 0) {
        return self;
    }

    GPSData gpsData;
    char buffer[GPS_BUFFER_SIZE];  // Criando um buffer para evitar modificar a string original
    strncpy(buffer, self->gpsLine, GPS_BUFFER_SIZE - 1);
    buffer[GPS_BUFFER_SIZE - 1] = '\0';  // Garante que a string está terminada corretamente

    char *token;
    int field_index = 0;

    token = strtok(buffer, ",");  // Agora usamos a cópia mutável
    while (token != NULL) {
        switch (field_index) {
            case 1:
                strncpy(gpsData.time, token, sizeof(gpsData.time) - 1);
                gpsData.time[sizeof(gpsData.time) - 1] = '\0';
                break;
            case 2:
                strncpy(gpsData.latitude, token, sizeof(gpsData.latitude) - 1);
                gpsData.latitude[sizeof(gpsData.latitude) - 1] = '\0';
                break;
            case 3:
                strncpy(gpsData.lat_dir, token, sizeof(gpsData.lat_dir) - 1);
                gpsData.lat_dir[sizeof(gpsData.lat_dir) - 1] = '\0';
                break;
            case 4:
                strncpy(gpsData.longitude, token, sizeof(gpsData.longitude) - 1);
                gpsData.longitude[sizeof(gpsData.longitude) - 1] = '\0';
                break;
            case 5:
                strncpy(gpsData.lon_dir, token, sizeof(gpsData.lon_dir) - 1);
                gpsData.lon_dir[sizeof(gpsData.lon_dir) - 1] = '\0';
                break;
            case 6:
                gpsData.fix_quality = atoi(token);
                break;
            case 7:
                gpsData.num_satellites = atoi(token);
                break;
            case 8:
                gpsData.hdop = atof(token);
                break;
            case 9:
                gpsData.altitude = atof(token);
                break;
            case 10:
                strncpy(gpsData.alt_unit, token, sizeof(gpsData.alt_unit) - 1);
                gpsData.alt_unit[sizeof(gpsData.alt_unit) - 1] = '\0';
                break;
            default:
                break;
        }

        token = strtok(NULL, ",");
        field_index++;
    }

    self->data = gpsData;

    if (self->print) {
        GPS_PrintData(self);
    }

    return self;
}

Gps* GPS_PrintData(Gps *self) {
    GPSData gpsData = self->data;

    if (gpsData.fix_quality < 1 || gpsData.fix_quality > 5) {
        return self;
    }

    // Formata o horário UTC
    GPS_formatTime(gpsData.time);

    // Converte e formata a latitude
    double latitude = GPS_convertToDecimal(gpsData.latitude, gpsData.lat_dir);
    printf("Latitude: %.5f\n", latitude);

    // Converte e formata a longitude
    double longitude = GPS_convertToDecimal(gpsData.longitude, gpsData.lon_dir);
    printf("Longitude: %.5f\n", longitude);

    // Imprime os demais dados
    printf("Fix: %d\n", gpsData.fix_quality);
    printf("Satelites: %d\n", gpsData.num_satellites);
    printf("HDOP: %.1f\n", gpsData.hdop);
    printf("Altitude: %.1f %s\n", gpsData.altitude, gpsData.alt_unit);
    printf("------------------------------------------------------\n");

    return self;
}

void GPS_formatTime(char *time) {
    char hh[3] = {0};
    char mm[3] = {0};
    char ss[3] = {0};

    strncpy(hh, time, 2);
    strncpy(mm, time + 2, 2);
    strncpy(ss, time + 4, 2);

    printf("Horario UTC: %s:%s:%s\n", hh, mm, ss);
}

double GPS_convertToDecimal(char *value, char *direction) {
    double degrees = 0.0;
    double minutes = 0.0;
    char degreesStr[3] = {0};
    char minutesStr[10] = {0};

    strncpy(degreesStr, value, 2);
    strncpy(minutesStr, value + 2, 8);

    degrees = atof(degreesStr);
    minutes = atof(minutesStr);

    double decimal = degrees + (minutes / 60.0);

    if (direction[0] == 'S' || direction[0] == 'W') {
        decimal = -decimal;
    }

    return decimal;
}

void GPS_Callback(Gps *self, UART_HandleTypeDef *huart) {
    static uint16_t index = 0;
    self->gpsLine[index++] = self->gpsBuffer[0];

    if (self->gpsBuffer[0] == '\n' && index > 1 && self->gpsLine[index - 2] == '\r') {
        self->gpsLine[index - 2] = '\0';
        index = 0;
        //printf("Received GPS Line: %s\n", self->gpsLine);
        GPS_ProcessData(self);
    } else if (index >= GPS_BUFFER_SIZE) {
        index = 0;
    }

    HAL_UART_Receive_IT(self->huart, (uint8_t *)&self->gpsBuffer[0], 1);
}

Gps* GPS_init(Gps *self, UART_HandleTypeDef *huart, bool print){
	self->huart = huart;
	self->print = print;

	HAL_UART_Receive_IT(self->huart, (uint8_t *)&self->gpsBuffer[0], 1);

	return self;
}
