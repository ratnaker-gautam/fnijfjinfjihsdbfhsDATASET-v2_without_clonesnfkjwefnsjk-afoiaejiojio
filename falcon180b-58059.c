//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME_STEPS 1000
#define MIN_TEMPERATURE -10
#define MAX_TEMPERATURE 40
#define DELTA_T 0.1

int main() {
    int i, j;
    float temperature[MAX_TIME_STEPS];
    float humidity[MAX_TIME_STEPS];
    float wind_speed[MAX_TIME_STEPS];
    float pressure[MAX_TIME_STEPS];
    float cloudiness[MAX_TIME_STEPS];
    float precipitation[MAX_TIME_STEPS];
    float solar_radiation[MAX_TIME_STEPS];
    float evapotranspiration[MAX_TIME_STEPS];
    float runoff[MAX_TIME_STEPS];
    float soil_moisture[MAX_TIME_STEPS];

    srand(time(NULL));

    for (i = 0; i < MAX_TIME_STEPS; i++) {
        temperature[i] = MIN_TEMPERATURE + (DELTA_T * i);
        humidity[i] = rand() % 101;
        wind_speed[i] = rand() % 101;
        pressure[i] = rand() % 101;
        cloudiness[i] = rand() % 101;
        precipitation[i] = rand() % 101;
        solar_radiation[i] = rand() % 101;
        evapotranspiration[i] = rand() % 101;
        runoff[i] = rand() % 101;
        soil_moisture[i] = rand() % 101;
    }

    for (i = 0; i < MAX_TIME_STEPS; i++) {
        printf("Time step %d:\n", i);
        printf("Temperature: %.2f\n", temperature[i]);
        printf("Humidity: %.2f%%\n", humidity[i]);
        printf("Wind speed: %.2f m/s\n", wind_speed[i]);
        printf("Pressure: %.2f hPa\n", pressure[i]);
        printf("Cloudiness: %.2f%%\n", cloudiness[i]);
        printf("Precipitation: %.2f mm\n", precipitation[i]);
        printf("Solar radiation: %.2f W/m^2\n", solar_radiation[i]);
        printf("Evapotranspiration: %.2f mm\n", evapotranspiration[i]);
        printf("Runoff: %.2f mm\n", runoff[i]);
        printf("Soil moisture: %.2f%%\n", soil_moisture[i]);
        printf("\n");
    }

    return 0;
}