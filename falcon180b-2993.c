//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_WEATHER_TYPES 5
#define NUM_DAYS 30

enum WeatherType {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    STORMY
};

struct City {
    char name[20];
    int temperature;
    enum WeatherType weather;
};

void generateRandomWeather(struct City *city) {
    int randomWeatherType = rand() % NUM_WEATHER_TYPES;

    switch (randomWeatherType) {
        case 0:
            city->weather = SUNNY;
            break;
        case 1:
            city->weather = CLOUDY;
            break;
        case 2:
            city->weather = RAINY;
            break;
        case 3:
            city->weather = SNOWY;
            break;
        case 4:
            city->weather = STORMY;
            break;
    }

    if (city->weather == RAINY || city->weather == SNOWY) {
        city->temperature -= 5;
    } else if (city->weather == STORMY) {
        city->temperature -= 10;
    }
}

void printCityWeather(struct City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d\n", city.temperature);
    printf("Weather: ");

    switch (city.weather) {
        case SUNNY:
            printf("Sunny\n");
            break;
        case CLOUDY:
            printf("Cloudy\n");
            break;
        case RAINY:
            printf("Rainy\n");
            break;
        case SNOWY:
            printf("Snowy\n");
            break;
        case STORMY:
            printf("Stormy\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    struct City cities[NUM_CITIES];

    for (int i = 0; i < NUM_CITIES; i++) {
        strcpy(cities[i].name, "City");
        cities[i].temperature = rand() % 41 + 20; // Temperature between 20 and 60 degrees
        generateRandomWeather(&cities[i]);
    }

    for (int i = 0; i < NUM_DAYS; i++) {
        for (int j = 0; j < NUM_CITIES; j++) {
            printCityWeather(cities[j]);
        }
    }

    return 0;
}