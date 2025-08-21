//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

enum Weather {
    SUNNY,
    CLOUDY,
    RAINY,
    THUNDERSTORM
};

struct Day {
    int temperature;
    enum Weather weather;
};

void generate_weather(struct Day *day) {
    int random = rand() % 4;

    switch (random) {
        case 0:
            day->temperature = rand() % 31 + 20;
            day->weather = SUNNY;
            break;
        case 1:
            day->temperature = rand() % 26 + 15;
            day->weather = CLOUDY;
            break;
        case 2:
            day->temperature = rand() % 21 + 10;
            day->weather = RAINY;
            break;
        case 3:
            day->temperature = rand() % 16 + 5;
            day->weather = THUNDERSTORM;
            break;
    }
}

void print_day(struct Day day) {
    printf("Day %d: ", day.weather);

    switch (day.weather) {
        case SUNNY:
            printf("Sunny with a high of %d\n", day.temperature);
            break;
        case CLOUDY:
            printf("Cloudy with a high of %d\n", day.temperature);
            break;
        case RAINY:
            printf("Rainy with a high of %d\n", day.temperature);
            break;
        case THUNDERSTORM:
            printf("Thunderstorm with a high of %d\n", day.temperature);
            break;
    }
}

int main() {
    srand(time(NULL));

    struct Day days[DAYS_IN_WEEK];

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        generate_weather(&days[i]);
    }

    printf("Weather forecast for the week:\n");

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        print_day(days[i]);
    }

    return 0;
}