//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define MAX_WEATHER_TYPES 5

struct City {
    char name[20];
    int temperature;
    int humidity;
    int windSpeed;
    int cloudCoverage;
};

struct WeatherType {
    char name[20];
    int temperatureRange;
    int humidityRange;
    int windSpeedRange;
    int cloudCoverageRange;
};

void generateCity(struct City *city) {
    city->temperature = rand() % 40 + 10;
    city->humidity = rand() % 90 + 10;
    city->windSpeed = rand() % 30 + 10;
    city->cloudCoverage = rand() % 100;
}

void generateWeatherType(struct WeatherType *weatherType) {
    weatherType->temperatureRange = rand() % 30 + 10;
    weatherType->humidityRange = rand() % 60 + 10;
    weatherType->windSpeedRange = rand() % 20 + 10;
    weatherType->cloudCoverageRange = rand() % 50;
}

void generateCities(struct City cities[MAX_CITIES]) {
    for (int i = 0; i < MAX_CITIES; i++) {
        generateCity(&cities[i]);
    }
}

void generateWeatherTypes(struct WeatherType weatherTypes[MAX_WEATHER_TYPES]) {
    for (int i = 0; i < MAX_WEATHER_TYPES; i++) {
        generateWeatherType(&weatherTypes[i]);
    }
}

int main() {
    struct City cities[MAX_CITIES];
    struct WeatherType weatherTypes[MAX_WEATHER_TYPES];

    srand(time(NULL));

    generateCities(cities);
    generateWeatherTypes(weatherTypes);

    for (int i = 0; i < MAX_CITIES; i++) {
        printf("City %d: %s\n", i + 1, cities[i].name);
        printf("Temperature: %d\n", cities[i].temperature);
        printf("Humidity: %d\n", cities[i].humidity);
        printf("Wind Speed: %d\n", cities[i].windSpeed);
        printf("Cloud Coverage: %d\n\n", cities[i].cloudCoverage);
    }

    for (int i = 0; i < MAX_WEATHER_TYPES; i++) {
        printf("Weather Type %d: %s\n", i + 1, weatherTypes[i].name);
        printf("Temperature Range: %d - %d\n", weatherTypes[i].temperatureRange - 10, weatherTypes[i].temperatureRange + 10);
        printf("Humidity Range: %d - %d\n", weatherTypes[i].humidityRange - 10, weatherTypes[i].humidityRange + 10);
        printf("Wind Speed Range: %d - %d\n", weatherTypes[i].windSpeedRange - 10, weatherTypes[i].windSpeedRange + 10);
        printf("Cloud Coverage Range: %d - %d\n\n", weatherTypes[i].cloudCoverageRange - 10, weatherTypes[i].cloudCoverageRange + 10);
    }

    return 0;
}