//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RAINDROPS 1000
#define MAX_CLOUDS 100
#define MIN_TEMPERATURE 0
#define MAX_TEMPERATURE 100
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int cloudiness;
    int rainDrops;
} Weather;

void initWeather(Weather* weather) {
    weather->temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
    weather->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    weather->windSpeed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    weather->cloudiness = rand() % (MAX_CLOUDS - 1) + 1;
    weather->rainDrops = 0;
}

void updateWeather(Weather* weather) {
    weather->temperature += rand() % 5 - 2;
    weather->humidity += rand() % 5 - 2;
    weather->windSpeed += rand() % 5 - 2;
    weather->cloudiness += rand() % 3 - 1;
    weather->rainDrops += rand() % 3 - 1;
}

void printWeather(const Weather* weather) {
    printf("Temperature: %d\n", weather->temperature);
    printf("Humidity: %d\n", weather->humidity);
    printf("Wind Speed: %d\n", weather->windSpeed);
    printf("Cloudiness: %d\n", weather->cloudiness);
    printf("Rain Drops: %d\n", weather->rainDrops);
}

int main() {
    srand(time(NULL));

    Weather weather;
    initWeather(&weather);

    int minutes = 0;
    while (minutes < 60) {
        updateWeather(&weather);
        printWeather(&weather);
        printf("Minutes: %d\n", minutes);
        minutes++;
        sleep(1);
    }

    return 0;
}