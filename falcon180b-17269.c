//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define WEATHER_TYPES_STRINGS {"Sunny", "Cloudy", "Rainy", "Stormy", "Snowy"}

typedef struct {
    char *name;
    int temperature;
    int humidity;
    int windSpeed;
    int chanceOfPrecipitation;
} Weather;

void generateWeather(Weather *weather) {
    srand(time(NULL));
    weather->temperature = rand() % 40 + 1;
    weather->humidity = rand() % 20 + 1;
    weather->windSpeed = rand() % 20 + 1;
    weather->chanceOfPrecipitation = rand() % 100;

    switch (weather->chanceOfPrecipitation) {
        case 0:
            weather->name = "Sunny";
            break;
        case 1:
            weather->name = "Cloudy";
            break;
        case 2:
            weather->name = "Rainy";
            break;
        case 3:
            weather->name = "Stormy";
            break;
        case 4:
            weather->name = "Snowy";
            break;
        default:
            weather->name = "Unknown";
            break;
    }
}

void printWeather(Weather weather) {
    printf("Current weather: %s\n", weather.name);
    printf("Temperature: %d°C\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);
    printf("Wind speed: %d m/s\n", weather.windSpeed);
    printf("Chance of precipitation: %d%%\n", weather.chanceOfPrecipitation);
}

int main() {
    Weather weather;
    int i;

    for (i = 0; i < 10; i++) {
        generateWeather(&weather);
        printWeather(weather);
    }

    return 0;
}