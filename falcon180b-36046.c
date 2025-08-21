//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_TEMP -10
#define MAX_TEMP 40
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 50
#define MIN_AIR_PRESSURE 960
#define MAX_AIR_PRESSURE 1050

#define NUM_DAYS 7
#define NUM_HOURS_PER_DAY 24

typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
    int air_pressure;
} Weather;

void generate_weather(Weather* weather) {
    srand(time(NULL));
    weather->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    weather->wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    weather->air_pressure = rand() % (MAX_AIR_PRESSURE - MIN_AIR_PRESSURE + 1) + MIN_AIR_PRESSURE;
}

void print_weather(const Weather* weather) {
    printf("Temperature: %d\n", weather->temperature);
    printf("Humidity: %d%\n", weather->humidity);
    printf("Wind speed: %d m/s\n", weather->wind_speed);
    printf("Air pressure: %d hPa\n", weather->air_pressure);
}

int main() {
    Weather weather[NUM_DAYS][NUM_HOURS_PER_DAY];
    int i, j;

    for (i = 0; i < NUM_DAYS; ++i) {
        for (j = 0; j < NUM_HOURS_PER_DAY; ++j) {
            generate_weather(&weather[i][j]);
            print_weather(&weather[i][j]);
        }
    }

    return 0;
}