//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100
#define SUNNY 1
#define CLOUDY 2
#define RAINY 3
#define THUNDERSTORM 4

int main() {
    int weather[MAX];
    int i, j;
    srand(time(NULL));

    // Initialize weather with sunny days
    for (i = 0; i < MAX; i++) {
        weather[i] = SUNNY;
    }

    // Add some variation to the weather
    for (i = 0; i < 10; i++) {
        j = rand() % MAX;
        if (weather[j] == SUNNY) {
            weather[j] = CLOUDY;
        }
        else if (weather[j] == CLOUDY) {
            weather[j] = RAINY;
        }
        else if (weather[j] == RAINY) {
            weather[j] = THUNDERSTORM;
        }
        else {
            weather[j] = SUNNY;
        }
    }

    // Print the weather forecast
    printf("Weather Forecast:\n");
    for (i = 0; i < MAX; i++) {
        switch (weather[i]) {
            case SUNNY:
                printf("Day %d will be sunny.\n", i + 1);
                break;
            case CLOUDY:
                printf("Day %d will be cloudy.\n", i + 1);
                break;
            case RAINY:
                printf("Day %d will be rainy.\n", i + 1);
                break;
            case THUNDERSTORM:
                printf("Day %d will have thunderstorms.\n", i + 1);
                break;
            default:
                printf("Day %d's weather is unknown.\n", i + 1);
                break;
        }
    }

    return 0;
}