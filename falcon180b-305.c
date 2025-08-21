//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60

enum WeatherType {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
};

struct Weather {
    enum WeatherType type;
    int temperature;
    int humidity;
    int windSpeed;
};

void generateWeather(struct Weather* weather) {
    int random = rand() % 4;
    switch (random) {
        case 0:
            weather->type = SUNNY;
            weather->temperature = rand() % 30 + 20;
            weather->humidity = rand() % 100;
            weather->windSpeed = rand() % 10 + 1;
            break;
        case 1:
            weather->type = CLOUDY;
            weather->temperature = rand() % 20 + 10;
            weather->humidity = rand() % 100;
            weather->windSpeed = rand() % 10 + 1;
            break;
        case 2:
            weather->type = RAINY;
            weather->temperature = rand() % 15 + 5;
            weather->humidity = rand() % 100 + 70;
            weather->windSpeed = rand() % 10 + 1;
            break;
        case 3:
            weather->type = SNOWY;
            weather->temperature = rand() % 10 - 5;
            weather->humidity = rand() % 100 + 80;
            weather->windSpeed = rand() % 10 + 1;
            break;
    }
}

void printWeather(struct Weather weather) {
    switch (weather.type) {
        case SUNNY:
            printf("Sunny with %d degrees Celsius\n", weather.temperature);
            break;
        case CLOUDY:
            printf("Cloudy with %d degrees Celsius\n", weather.temperature);
            break;
        case RAINY:
            printf("Rainy with %d degrees Celsius\n", weather.temperature);
            break;
        case SNOWY:
            printf("Snowy with %d degrees Celsius\n", weather.temperature);
            break;
    }
}

int main() {
    srand(time(NULL));

    struct Weather weather;
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        for (int j = 0; j < HOURS_IN_DAY; j++) {
            generateWeather(&weather);
            printWeather(weather);
        }
    }

    return 0;
}