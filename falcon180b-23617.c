//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_RAIN 100
#define MAX_WIND 100
#define MAX_TEMP 100
#define MIN_TEMP -100
#define SUNNY 0
#define RAINY 1
#define CLOUDY 2
#define WINDY 3

struct Weather {
    int type;
    int rain;
    int wind;
    int temp;
};

struct Weather generateWeather() {
    struct Weather weather;
    int randType = rand() % 4;
    int randRain = rand() % MAX_RAIN;
    int randWind = rand() % MAX_WIND;
    int randTemp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

    switch (randType) {
        case 0:
            weather.type = SUNNY;
            break;
        case 1:
            weather.type = RAINY;
            weather.rain = randRain;
            break;
        case 2:
            weather.type = CLOUDY;
            break;
        case 3:
            weather.type = WINDY;
            weather.wind = randWind;
            break;
    }

    weather.temp = randTemp;

    return weather;
}

void printWeather(struct Weather weather) {
    switch (weather.type) {
        case SUNNY:
            printf("Sunny day with %d degrees Celsius.\n", weather.temp);
            break;
        case RAINY:
            printf("Rainy day with %d mm of rain and %d degrees Celsius.\n", weather.rain, weather.temp);
            break;
        case CLOUDY:
            printf("Cloudy day with %d degrees Celsius.\n", weather.temp);
            break;
        case WINDY:
            printf("Windy day with %d m/s wind and %d degrees Celsius.\n", weather.wind, weather.temp);
            break;
    }
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    int days = rand() % 31 + 7;

    for (int i = 0; i < days; i++) {
        struct Weather weather = generateWeather();
        printWeather(weather);
    }

    return 0;
}