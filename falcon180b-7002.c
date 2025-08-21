//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define NUM_DAYS 7
#define NUM_HOURS 24
#define NUM_MINUTES 60
#define NUM_SECONDS 60

enum {
    CLEAR_SKY = 0,
    CLOUDY = 1,
    RAINY = 2,
    STORMY = 3
};

void update_weather(int *weather, int chance_of_change) {
    if (*weather == CLEAR_SKY && rand() % 100 < chance_of_change) {
        *weather = CLOUDY;
    } else if (*weather == CLOUDY && rand() % 100 < chance_of_change) {
        *weather = RAINY;
    } else if (*weather == RAINY && rand() % 100 < chance_of_change) {
        *weather = STORMY;
    } else if (*weather == STORMY && rand() % 100 < chance_of_change) {
        *weather = CLEAR_SKY;
    }
}

void print_weather(int weather) {
    switch (weather) {
        case CLEAR_SKY:
            printf("Clear sky\n");
            break;
        case CLOUDY:
            printf("Cloudy\n");
            break;
        case RAINY:
            printf("Rainy\n");
            break;
        case STORMY:
            printf("Stormy\n");
            break;
    }
}

void simulate_day(int weather, int temp, int humidity, int wind_speed) {
    int i;
    for (i = 0; i < NUM_HOURS; ++i) {
        print_weather(weather);
        printf("Current temperature: %d degrees Celsius\n", temp);
        printf("Humidity: %d%%\n", humidity);
        printf("Wind speed: %d m/s\n", wind_speed);
        printf("-----\n");
        update_weather(&weather, 10);
        // Sleep for one hour
        sleep(1);
    }
}

int main() {
    srand(time(NULL));
    int weather = CLEAR_SKY;
    int temp = rand() % 31 + 20;
    int humidity = rand() % 81;
    int wind_speed = rand() % 21 + 5;

    printf("Weather forecast for the next %d days:\n", NUM_DAYS);

    for (int i = 0; i < NUM_DAYS; ++i) {
        simulate_day(weather, temp, humidity, wind_speed);
    }

    return 0;
}