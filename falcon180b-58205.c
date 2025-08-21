//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_WEATHER_TYPES 10

typedef struct {
    char name[20];
    int x;
    int y;
} City;

typedef struct {
    char name[20];
    int temperature;
    int humidity;
    int pressure;
} Weather;

void init_weather(Weather *weather) {
    weather->temperature = rand() % 40 + 1;
    weather->humidity = rand() % 90 + 10;
    weather->pressure = rand() % 30 + 1;
}

void print_weather(Weather *weather) {
    printf("Temperature: %d\n", weather->temperature);
    printf("Humidity: %d\n", weather->humidity);
    printf("Pressure: %d\n", weather->pressure);
}

int main() {
    srand(time(NULL));

    City cities[MAX_CITIES];
    Weather weathers[MAX_WEATHER_TYPES];

    // Initialize cities
    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].x = rand() % 100 + 1;
        cities[i].y = rand() % 100 + 1;
        sprintf(cities[i].name, "City %d", i + 1);
    }

    // Initialize weather types
    for (int i = 0; i < MAX_WEATHER_TYPES; i++) {
        init_weather(&weathers[i]);
        sprintf(weathers[i].name, "Weather %d", i + 1);
    }

    // Simulate weather changes in each city
    for (int t = 0; t < 100; t++) {
        for (int i = 0; i < MAX_CITIES; i++) {
            int weather_index = rand() % MAX_WEATHER_TYPES;
            printf("City %s is experiencing %s\n", cities[i].name, weathers[weather_index].name);
            print_weather(&weathers[weather_index]);
        }
    }

    return 0;
}