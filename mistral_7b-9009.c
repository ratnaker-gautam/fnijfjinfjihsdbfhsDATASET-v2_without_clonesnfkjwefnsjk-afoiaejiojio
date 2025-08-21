//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_DAYS 7

typedef enum { SUNNY, CLOUDS, RAIN, SNOW } Weather;

void print_weather(Weather w) {
    switch (w) {
        case SUNNY:
            printf("It's a beautiful sunny day!\n");
            break;
        case CLOUDS:
            printf("The sky is covered in clouds.\n");
            break;
        case RAIN:
            printf("It's raining today.\n");
            break;
        case SNOW:
            printf("Snow is falling from the sky.\n");
            break;
        default:
            printf("Invalid weather condition!\n");
            break;
    }
}

int main() {
    srand(time(NULL));
    int temperatures[NUM_DAYS] = {0};
    Weather weather[NUM_DAYS] = {SUNNY};

    for (int i = 0; i < NUM_DAYS; ++i) {
        temperatures[i] = rand() % 30 + 5;
        if (temperatures[i] < 10) {
            weather[i] = SNOW;
        } else if (temperatures[i] > 20) {
            weather[i] = RAIN;
        }
    }

    printf("Weather forecast for the next week:\n");
    for (int i = 0; i < NUM_DAYS; ++i) {
        printf("Day %d: ", i + 1);
        print_weather(weather[i]);
        printf("The temperature will be %d degrees Celsius.\n", temperatures[i]);
    }

    return 0;
}