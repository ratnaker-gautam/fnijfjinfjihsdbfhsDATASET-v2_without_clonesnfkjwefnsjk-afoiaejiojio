//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365

enum Weather {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
};

struct Day {
    int temperature;
    enum Weather weather;
};

void generate_weather(struct Day *day) {
    int random = rand() % 4;

    switch (random) {
        case 0:
            day->weather = SUNNY;
            day->temperature = rand() % 31 + 20;
            break;
        case 1:
            day->weather = CLOUDY;
            day->temperature = rand() % 21 + 10;
            break;
        case 2:
            day->weather = RAINY;
            day->temperature = rand() % 16 + 5;
            break;
        case 3:
            day->weather = SNOWY;
            day->temperature = rand() % 11 - 5;
            break;
    }
}

void print_day(struct Day day) {
    printf("Day %d: ", day.temperature);

    switch (day.weather) {
        case SUNNY:
            printf("Sunny\n");
            break;
        case CLOUDY:
            printf("Cloudy\n");
            break;
        case RAINY:
            printf("Rainy\n");
            break;
        case SNOWY:
            printf("Snowy\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    struct Day days[MAX_DAYS];

    for (int i = 0; i < MAX_DAYS; i++) {
        generate_weather(&days[i]);
        print_day(days[i]);
    }

    return 0;
}