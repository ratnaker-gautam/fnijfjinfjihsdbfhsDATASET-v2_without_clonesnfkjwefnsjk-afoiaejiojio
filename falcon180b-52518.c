//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MIN_TEMP -50
#define MAX_TEMP 50
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND 0
#define MAX_WIND 50
#define MIN_CLOUD 0
#define MAX_CLOUD 100

struct Weather {
    int temperature;
    int humidity;
    int wind;
    int cloudCover;
};

void generateWeather(struct Weather *weather, int day) {
    srand(time(NULL));

    int temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    int humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    int wind = rand() % (MAX_WIND - MIN_WIND + 1) + MIN_WIND;
    int cloudCover = rand() % (MAX_CLOUD - MIN_CLOUD + 1) + MIN_CLOUD;

    weather->temperature = temperature;
    weather->humidity = humidity;
    weather->wind = wind;
    weather->cloudCover = cloudCover;
}

void printWeather(struct Weather weather) {
    printf("Temperature: %d\n", weather.temperature);
    printf("Humidity: %d\n", weather.humidity);
    printf("Wind: %d\n", weather.wind);
    printf("Cloud Cover: %d\n", weather.cloudCover);
}

int main() {
    struct Weather weather;
    int day;

    for (day = 1; day <= MAX_DAYS; day++) {
        generateWeather(&weather, day);
        printWeather(weather);
    }

    return 0;
}