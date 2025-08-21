//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TEMP_MIN 0
#define TEMP_MAX 100

#define HUMIDITY_MIN 0
#define HUMIDITY_MAX 100

#define WIND_SPEED_MIN 0
#define WIND_SPEED_MAX 100

#define PRESSURE_MIN 0
#define PRESSURE_MAX 1000

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int pressure;
} Weather;

void generateRandomWeather(Weather* weather) {
    srand(time(NULL));

    weather->temperature = rand() % (TEMP_MAX - TEMP_MIN + 1) + TEMP_MIN;
    weather->humidity = rand() % (HUMIDITY_MAX - HUMIDITY_MIN + 1) + HUMIDITY_MIN;
    weather->windSpeed = rand() % (WIND_SPEED_MAX - WIND_SPEED_MIN + 1) + WIND_SPEED_MIN;
    weather->pressure = rand() % (PRESSURE_MAX - PRESSURE_MIN + 1) + PRESSURE_MIN;
}

void printWeather(Weather weather) {
    printf("Temperature: %d\n", weather.temperature);
    printf("Humidity: %d\n", weather.humidity);
    printf("Wind Speed: %d\n", weather.windSpeed);
    printf("Pressure: %d\n", weather.pressure);
}

int main() {
    Weather weather;
    int i;

    for (i = 0; i < 10; i++) {
        generateRandomWeather(&weather);
        printWeather(weather);
        printf("\n");
    }

    return 0;
}