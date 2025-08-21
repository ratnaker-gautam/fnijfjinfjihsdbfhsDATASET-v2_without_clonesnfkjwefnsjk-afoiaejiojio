//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CITY_COUNT 5
#define WEATHER_TYPES 6

struct City {
    char name[20];
    int temperature;
    int humidity;
    int windSpeed;
    int weatherType;
};

enum WeatherType {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM,
    SNOWY,
    FOGGY
};

void generateWeatherData(struct City* cities, int cityCount) {
    srand(time(NULL));
    for(int i=0; i<cityCount; i++) {
        cities[i].temperature = rand() % 41 - 20;
        cities[i].humidity = rand() % 101;
        cities[i].windSpeed = rand() % 31 + 10;
        cities[i].weatherType = rand() % WEATHER_TYPES;
    }
}

void printCityWeather(struct City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d°C\n", city.temperature);
    printf("Humidity: %d%%\n", city.humidity);
    printf("Wind Speed: %d km/h\n", city.windSpeed);
    printf("Weather Type: ");
    switch(city.weatherType) {
        case SUNNY:
            printf("Sunny\n");
            break;
        case CLOUDY:
            printf("Cloudy\n");
            break;
        case RAINY:
            printf("Rainy\n");
            break;
        case THUNDERSTORM:
            printf("Thunderstorm\n");
            break;
        case SNOWY:
            printf("Snowy\n");
            break;
        case FOGGY:
            printf("Foggy\n");
            break;
    }
}

int main() {
    struct City cities[CITY_COUNT];
    generateWeatherData(cities, CITY_COUNT);

    printf("Weather Report:\n");
    for(int i=0; i<CITY_COUNT; i++) {
        printCityWeather(cities[i]);
    }

    return 0;
}