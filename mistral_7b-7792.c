//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define SIZE 100

typedef struct {
    int temperature;
    int humidity;
    int precipitation;
} Weather;

void generate_weather(Weather *weather);
void print_weather(const Weather *weather);
void weather_change(Weather *weather);

int main() {
    Weather weather[SIZE];
    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        generate_weather(&weather[i]);
        print_weather(&weather[i]);
        printf("\n");
        weather_change(&weather[i]);
        print_weather(&weather[i]);
        printf("\n");
    }

    return 0;
}

void generate_weather(Weather *weather) {
    weather->temperature = rand() % 30 + 10;
    weather->humidity = rand() % 101;
    weather->precipitation = rand() % 10;
}

void print_weather(const Weather *weather) {
    printf("Temperature: %d\n", weather->temperature);
    printf("Humidity: %d\n", weather->humidity);
    printf("Precipitation: %d\n", weather->precipitation);
}

void weather_change(Weather *weather) {
    int delta_temperature = rand() % 5 + 1;
    int delta_humidity = rand() % 5 + 1;
    int delta_precipitation = rand() % 3;

    weather->temperature += delta_temperature;
    weather->humidity += delta_humidity;
    weather->precipitation += delta_precipitation;

    if (weather->precipitation > 2) {
        weather->precipitation = 0;
        generate_weather(weather);
        print_weather(weather);
    }
}