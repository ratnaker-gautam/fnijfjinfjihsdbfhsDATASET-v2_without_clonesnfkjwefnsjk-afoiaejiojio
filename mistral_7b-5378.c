//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CITIES_COUNT 5
#define WEATHER_TYPES_COUNT 4

typedef struct {
    char name[20];
    float temperature;
    int precipitation;
} City;

typedef enum {SUNNY, CLOUDY, RAINY, SNOWY} WeatherType;

City cities[CITIES_COUNT] = {
    {"New York", -12.5, 0},
    {"Los Angeles", 27.5, 0},
    {"Chicago", 5.5, 0},
    {"Miami", 23.5, 0},
    {"Seattle", 10.5, 0}
};

void setRandomWeather(City* city) {
    int randNum = rand() % WEATHER_TYPES_COUNT;
    switch (randNum) {
        case SUNNY:
            city->temperature += 5;
            break;
        case CLOUDY:
            city->temperature -= 3;
            city->precipitation = 10;
            break;
        case RAINY:
            city->temperature -= 10;
            city->precipitation = 50;
            break;
        case SNOWY:
            city->temperature -= 15;
            city->precipitation = 100;
            break;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < CITIES_COUNT; i++) {
        printf("\nCity: %s\n", cities[i].name);
        setRandomWeather(&cities[i]);
        printf("Current temperature: %.2f\n", cities[i].temperature);
        printf("Precipitation: %d\n", cities[i].precipitation);
    }

    return 0;
}