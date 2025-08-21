//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

enum weather {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM
};

void init_weather(enum weather *weather) {
    *weather = SUNNY;
}

void simulate_weather(enum weather *weather) {
    int chance_of_change = rand() % 100;

    if (*weather == SUNNY && chance_of_change < 30) {
        *weather = CLOUDY;
    } else if (*weather == CLOUDY && chance_of_change < 40) {
        *weather = RAINY;
    } else if (*weather == RAINY && chance_of_change < 20) {
        *weather = THUNDERSTORM;
    } else if (*weather == THUNDERSTORM && chance_of_change < 10) {
        *weather = SUNNY;
    }
}

void print_weather(enum weather weather) {
    switch (weather) {
        case SUNNY:
            printf("  +---+");
            printf("\n  |   |");
            printf("\n  +   +");
            printf("\n  |   |");
            printf("\n  +   +");
            break;
        case CLOUDY:
            printf("  +   +");
            printf("\n  |   |");
            printf("\n  +   +");
            printf("\n  |   |");
            printf("\n  +   +");
            break;
        case RAINY:
            printf("  +   +");
            printf("\n  |   |");
            printf("\n  +   +");
            printf("\n  |   |");
            printf("\n  +   +");
            break;
        case THUNDERSTORM:
            printf("  +   +");
            printf("\n  |   |");
            printf("\n  +   +");
            printf("\n  |   |");
            printf("\n  +   +");
            break;
    }
}

int main() {
    srand(time(NULL));

    enum weather weather = SUNNY;
    int duration = 0;

    while (duration < 60) {
        init_weather(&weather);
        simulate_weather(&weather);

        printf("\n");
        printf("Weather at minute %d:\n", duration);
        print_weather(weather);

        duration++;
        sleep(1);
    }

    return 0;
}