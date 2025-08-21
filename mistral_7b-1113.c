//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define CITY_NAMES 3
#define MIN_TEMP -20
#define MAX_TEMP 50

typedef struct {
    char name[CITY_NAMES];
    int temp;
    int precipitation;
    int weather;
} City;

enum WeatherType {
    SUNNY = 0,
    RAINY = 1,
    SNOWY = 2,
    WINDY = 3,
    FOG = 4
};

City cities[3];

void initialize_cities() {
    for (int i = 0; i < 3; ++i) {
        strcpy(cities[i].name, "City\0");
        cities[i].temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        cities[i].precipitation = rand() % 10 + 1;
        cities[i].weather = rand() % WEATHER_TYPES;
    }
}

void print_city(City city) {
    printf("\nName: %s", city.name);
    printf("\nTemperature: %d degrees Celsius", city.temp);
    printf("\nPrecipitation: %d mm", city.precipitation);
    switch (city.weather) {
        case SUNNY:
            printf("\nWeather: Sunny");
            break;
        case RAINY:
            printf("\nWeather: Rainy");
            break;
        case SNOWY:
            printf("\nWeather: Snowy");
            break;
        case WINDY:
            printf("\nWeather: Windy");
            break;
        case FOG:
            printf("\nWeather: Foggy");
            break;
    }
}

int main() {
    srand(time(NULL));

    initialize_cities();

    for (int i = 0; i < 3; ++i) {
        print_city(cities[i]);
    }

    printf("\nPress enter to exit...");
    getchar();

    return 0;
}