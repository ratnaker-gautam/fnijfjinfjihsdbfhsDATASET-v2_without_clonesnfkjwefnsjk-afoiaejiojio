//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_YEAR 365
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

enum {
    CLEAR_SKY = 0,
    CLOUDY = 1,
    RAINY = 2,
    THUNDERSTORM = 3
};

struct day {
    int temperature;
    int weather;
};

void generate_weather(struct day *day) {
    srand(time(NULL));
    int rand_num = rand() % 4;

    switch (rand_num) {
        case 0:
            day->weather = CLEAR_SKY;
            day->temperature = rand() % 30 + 10;
            break;
        case 1:
            day->weather = CLOUDY;
            day->temperature = rand() % 20 + 5;
            break;
        case 2:
            day->weather = RAINY;
            day->temperature = rand() % 20 + 5;
            break;
        case 3:
            day->weather = THUNDERSTORM;
            day->temperature = rand() % 20 + 5;
            break;
    }
}

void print_weather(struct day day) {
    switch (day.weather) {
        case CLEAR_SKY:
            printf("The sky is clear and the temperature is %d degrees.\n", day.temperature);
            break;
        case CLOUDY:
            printf("The sky is cloudy and the temperature is %d degrees.\n", day.temperature);
            break;
        case RAINY:
            printf("It's raining and the temperature is %d degrees.\n", day.temperature);
            break;
        case THUNDERSTORM:
            printf("There's a thunderstorm and the temperature is %d degrees.\n", day.temperature);
            break;
    }
}

int main() {
    struct day days[DAYS_IN_YEAR];

    for (int i = 0; i < DAYS_IN_YEAR; i++) {
        generate_weather(&days[i]);
        print_weather(days[i]);
    }

    return 0;
}