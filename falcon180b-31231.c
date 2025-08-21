//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define RAIN_CHANCE 30
#define SNOW_CHANCE 10

enum WEATHER { CLEAR, CLOUDY, RAINY, SNOWY };

void print_weather(enum WEATHER weather) {
    switch (weather) {
        case CLEAR:
            printf("+---+");
            for (int i = 0; i < WIDTH - 2; i++) {
                printf("----+");
            }
            printf("\n");
            break;
        case CLOUDY:
            printf("+   +");
            for (int i = 0; i < WIDTH - 2; i++) {
                printf("-   +");
            }
            printf("\n");
            break;
        case RAINY:
            printf("+   +");
            for (int i = 0; i < WIDTH - 2; i++) {
                printf("-*  +");
            }
            printf("\n");
            break;
        case SNOWY:
            printf("+   +");
            for (int i = 0; i < WIDTH - 2; i++) {
                printf("-   +");
            }
            printf("\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    int weather_chance = RAIN_CHANCE + SNOW_CHANCE;
    enum WEATHER weather = CLEAR;

    for (int i = 0; i < HEIGHT; i++) {
        weather = (enum WEATHER) (rand() % weather_chance);
        print_weather(weather);
    }

    return 0;
}