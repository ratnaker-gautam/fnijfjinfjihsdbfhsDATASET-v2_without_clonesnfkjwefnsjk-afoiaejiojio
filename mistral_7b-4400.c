//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define MIN_RADIATION 0
#define MAX_RADIATION 200
#define MIN_RAIN 0
#define MAX_RAIN 50
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 50

typedef struct {
    int radiation;
    int rain;
    int wind_speed;
} Weather;

void generate_weather(Weather* weather) {
    weather->radiation = rand() % (MAX_RADIATION - MIN_RADIATION + 1) + MIN_RADIATION;
    weather->rain = rand() % (MAX_RAIN - MIN_RAIN + 1) + MIN_RAIN;
    weather->wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
}

void print_weather(Weather weather) {
    printf("Radiation: %d\n", weather.radiation);
    printf("Rain: %d\n", weather.rain);
    printf("Wind Speed: %d\n", weather.wind_speed);
}

int main() {
    srand(time(NULL));

    Weather current_weather;

    for (int i = 0; i < SIZE; i++) {
        generate_weather(&current_weather);

        printf("\nPost-Apocalyptic Weather Report #%d:\n", i + 1);
        print_weather(current_weather);

        if (current_weather.radiation > 150) {
            printf("Radiation levels are dangerously high! Seek shelter immediately!\n");
            break;
        }

        current_weather.radiation -= 5; // Simulate the effect of time passing
    }

    return 0;
}