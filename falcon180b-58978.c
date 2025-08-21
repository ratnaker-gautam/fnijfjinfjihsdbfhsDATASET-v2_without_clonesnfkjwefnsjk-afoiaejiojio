//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define MIN_TEMP -20
#define MAX_TEMP 50
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 20
#define MIN_PRESSURE 0
#define MAX_PRESSURE 1000

typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
    int pressure;
} weather_data;

void generate_weather(weather_data *weather) {
    int temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    int humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    int wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    int pressure = rand() % (MAX_PRESSURE - MIN_PRESSURE + 1) + MIN_PRESSURE;

    weather->temperature = temp;
    weather->humidity = humidity;
    weather->wind_speed = wind_speed;
    weather->pressure = pressure;
}

void print_weather(weather_data *weather) {
    printf("Temperature: %d\n", weather->temperature);
    printf("Humidity: %d\n", weather->humidity);
    printf("Wind Speed: %d\n", weather->wind_speed);
    printf("Pressure: %d\n", weather->pressure);
}

int main() {
    srand(time(NULL));

    weather_data weather;
    for (int i = 0; i < SIZE; i++) {
        generate_weather(&weather);
        print_weather(&weather);
    }

    return 0;
}