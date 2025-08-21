//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_WEATHER_TYPES 4
#define NUM_DAYS 30

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
} WeatherType;

typedef struct {
    char name[20];
    int temperature;
    WeatherType weather;
} City;

void generateRandomWeather(City* city) {
    int randomWeather = rand() % NUM_WEATHER_TYPES;

    switch (randomWeather) {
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
    }
}

void printCityWeather(City city) {
    printf("City: %s\n", city.name);
    printf("Weather: %s\n", city.weather == SUNNY? "Sunny" : city.weather == CLOUDY? "Cloudy" : city.weather == RAINY? "Rainy" : "Snowy");
    printf("Temperature: %d°C\n\n", city.temperature);
}

int main() {
    srand(time(NULL));

    City cities[NUM_CITIES];

    for (int i = 0; i < NUM_CITIES; i++) {
        strcpy(cities[i].name, "City ");
        cities[i].name[7] = '0' + i;
        cities[i].temperature = rand() % 31 + 1;
        generateRandomWeather(&cities[i]);
    }

    printf("Weather forecast for the next 30 days:\n");

    for (int day = 1; day <= NUM_DAYS; day++) {
        for (int i = 0; i < NUM_CITIES; i++) {
            printCityWeather(cities[i]);
        }
    }

    return 0;
}