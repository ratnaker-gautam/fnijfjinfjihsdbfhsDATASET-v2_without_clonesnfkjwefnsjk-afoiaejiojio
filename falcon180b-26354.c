//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define MAX_RAIN 10
#define MIN_RAIN 0
#define MAX_TEMP 40
#define MIN_TEMP 0
#define MAX_WIND 20
#define MIN_WIND 0
#define MAX_CLOUD 20
#define MIN_CLOUD 0

typedef struct {
    int rain;
    int temp;
    int wind;
    int cloud;
} weather_t;

void init_weather(weather_t *weather) {
    weather->rain = rand() % (MAX_RAIN - MIN_RAIN + 1) + MIN_RAIN;
    weather->temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->wind = rand() % (MAX_WIND - MIN_WIND + 1) + MIN_WIND;
    weather->cloud = rand() % (MAX_CLOUD - MIN_CLOUD + 1) + MIN_CLOUD;
}

void print_weather(weather_t weather) {
    int rain_char;
    int temp_char;
    int wind_char;
    int cloud_char;

    if (weather.rain >= 5) {
        rain_char = '*';
    } else if (weather.rain >= 3) {
        rain_char = '-';
    } else {
        rain_char = '.';
    }

    if (weather.temp >= 15) {
        temp_char = '*';
    } else if (weather.temp >= 10) {
        temp_char = '-';
    } else {
        temp_char = '.';
    }

    if (weather.wind >= 10) {
        wind_char = '*';
    } else if (weather.wind >= 5) {
        wind_char = '-';
    } else {
        wind_char = '.';
    }

    if (weather.cloud >= 10) {
        cloud_char = '*';
    } else if (weather.cloud >= 5) {
        cloud_char = '-';
    } else {
        cloud_char = '.';
    }

    printf("Weather: %c%c%c%c\n", rain_char, temp_char, wind_char, cloud_char);
}

int main() {
    srand(time(NULL));

    weather_t weather;
    init_weather(&weather);

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            print_weather(weather);
        }
        printf("\n");
    }

    return 0;
}