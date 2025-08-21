//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define MIN_TEMP 0
#define MAX_TEMP 30

typedef enum { SUNNY, CLOUDS, RAIN, SNOW, WIND } WeatherType;

typedef struct {
    WeatherType type;
    int temperature;
} Weather;

Weather generateRandomWeather() {
    Weather w;
    int randomType = rand() % WEATHER_TYPES;

    switch (randomType) {
        case SUNNY:
            w.temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
            break;
        case CLOUDS:
            w.temperature = rand() % (MAX_TEMP / 2 + 1) + MIN_TEMP;
            break;
        case RAIN:
            w.temperature = rand() % (MAX_TEMP / 4 + 1) + MIN_TEMP;
            break;
        case SNOW:
            w.temperature = rand() % (MAX_TEMP / 6 + 1) + MIN_TEMP;
            break;
        case WIND:
            w.temperature = MIN_TEMP;
            break;
        default:
            w.type = SUNNY;
            w.temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
            break;
    }

    w.type = (WeatherType) randomType;
    return w;
}

void printWeather(Weather w) {
    switch (w.type) {
        case SUNNY:
            printf("Sunny day with temperature %d degrees Celsius.\n", w.temperature);
            break;
        case CLOUDS:
            printf("Cloudy day with temperature %d degrees Celsius.\n", w.temperature);
            break;
        case RAIN:
            printf("Rainy day with temperature %d degrees Celsius.\n", w.temperature);
            break;
        case SNOW:
            printf("Snowy day with temperature %d degrees Celsius.\n", w.temperature);
            break;
        case WIND:
            printf("Windy day with temperature %d degrees Celsius.\n", w.temperature);
            break;
        default:
            printf("Unexpected weather type encountered.\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        Weather weather = generateRandomWeather();
        printWeather(weather);
    }

    return 0;
}