//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_WEATHER_TYPES 5

typedef struct {
    char name[20];
    int temperature;
    int humidity;
    int windSpeed;
} City;

typedef struct {
    char name[20];
    int chance;
} WeatherType;

void generateCities(City cities[], int numCities) {
    for (int i = 0; i < numCities; i++) {
        sprintf(cities[i].name, "City%d", i + 1);
        cities[i].temperature = rand() % 40 + 1;
        cities[i].humidity = rand() % 100 + 1;
        cities[i].windSpeed = rand() % 20 + 1;
    }
}

void generateWeatherTypes(WeatherType weatherTypes[], int numWeatherTypes) {
    for (int i = 0; i < numWeatherTypes; i++) {
        sprintf(weatherTypes[i].name, "Weather Type%d", i + 1);
        weatherTypes[i].chance = rand() % 100 + 1;
    }
}

int main() {
    srand(time(NULL));

    City cities[MAX_CITIES];
    WeatherType weatherTypes[MAX_WEATHER_TYPES];

    int numCities = rand() % MAX_CITIES + 1;
    int numWeatherTypes = rand() % MAX_WEATHER_TYPES + 1;

    generateCities(cities, numCities);
    generateWeatherTypes(weatherTypes, numWeatherTypes);

    int weatherIndex = rand() % numWeatherTypes;
    printf("Current weather: %s\n", weatherTypes[weatherIndex].name);

    for (int i = 0; i < numCities; i++) {
        printf("City %s: Temperature %d°C, Humidity %d%, Wind Speed %d m/s\n", cities[i].name, cities[i].temperature, cities[i].humidity, cities[i].windSpeed);
    }

    return 0;
}