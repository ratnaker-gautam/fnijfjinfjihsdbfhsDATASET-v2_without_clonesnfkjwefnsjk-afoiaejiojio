//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CITY_COUNT 5
#define WEATHER_TYPE_COUNT 3
#define MIN_TEMP 0
#define MAX_TEMP 100

typedef struct {
    char name[30];
    int id;
    float temp;
    char weather[10];
} City;

typedef enum {SUNNY, CLOUDY, RAINY} WeatherType;

void initializeCities(City* cities) {
    for(int i = 0; i < CITY_COUNT; i++) {
        cities[i].id = i+1;
        strcpy(cities[i].name, "City");
        cities[i].temp = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
    }
}

void generateWeather(City* cities) {
    for(int i = 0; i < CITY_COUNT; i++) {
        int r = rand() % WEATHER_TYPE_COUNT;
        switch(r) {
            case SUNNY:
                strcpy(cities[i].weather, "Sunny");
                break;
            case CLOUDY:
                strcpy(cities[i].weather, "Cloudy");
                break;
            case RAINY:
                strcpy(cities[i].weather, "Rainy");
                break;
        }
    }
}

void printCities(City* cities) {
    printf("ID\tName\tTemperature\tWeather\n");
    for(int i = 0; i < CITY_COUNT; i++) {
        printf("%d\t%s\t%d\t%s\n", cities[i].id, cities[i].name, (int)cities[i].temp, cities[i].weather);
    }
}

int main() {
    City cities[CITY_COUNT];
    srand(time(NULL));
    initializeCities(cities);
    generateWeather(cities);
    printCities(cities);
    return 0;
}