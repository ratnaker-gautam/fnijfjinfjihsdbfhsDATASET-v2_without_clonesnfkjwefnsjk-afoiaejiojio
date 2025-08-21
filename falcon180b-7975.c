//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_WEATHER_TYPES 6

typedef struct {
    char name[30];
    int x;
    int y;
} City;

typedef struct {
    char name[10];
    int icon;
    int temperature;
} WeatherType;

City cities[MAX_CITIES];
WeatherType weatherTypes[MAX_WEATHER_TYPES];

void init() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].x = rand() % 100;
        cities[i].y = rand() % 100;
        sprintf(cities[i].name, "City %d", i + 1);
    }

    for (i = 0; i < MAX_WEATHER_TYPES; i++) {
        weatherTypes[i].name[0] = 'A' + i;
        weatherTypes[i].icon = i + 1;
        weatherTypes[i].temperature = rand() % 41 - 20;
    }
}

void printCity(City city) {
    printf("(%d, %d): %s\n", city.x, city.y, city.name);
}

void printWeatherType(WeatherType weatherType) {
    printf("Name: %s\nIcon: %d\nTemperature: %d\n", weatherType.name, weatherType.icon, weatherType.temperature);
}

int main() {
    init();

    int cityIndex = rand() % MAX_CITIES;
    City city = cities[cityIndex];

    int weatherTypeIndex = rand() % MAX_WEATHER_TYPES;
    WeatherType weatherType = weatherTypes[weatherTypeIndex];

    printf("Current weather in %s:\n", city.name);
    printWeatherType(weatherType);

    return 0;
}