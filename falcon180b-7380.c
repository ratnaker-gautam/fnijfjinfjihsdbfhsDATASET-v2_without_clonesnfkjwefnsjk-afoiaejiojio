//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define THUNDERSTORM 3

// Define weather patterns
#define CLEAR_SKIES 0
#define PARTLY_CLOUDY 1
#define OVERCAST 2
#define STORMY 3

// Define temperature ranges
#define FREEZING 0
#define COLD 1
#define MILD 2
#define WARM 3
#define HOT 4

int main() {
    int weatherCondition = SUNNY;
    int weatherPattern = CLEAR_SKIES;
    int temperature = MILD;

    srand(time(NULL));

    while (1) {
        printf("Current weather: ");

        switch (weatherCondition) {
            case SUNNY:
                printf("Sunny\n");
                break;
            case CLOUDY:
                printf("Cloudy\n");
                break;
            case RAINY:
                printf("Rainy\n");
                break;
            case THUNDERSTORM:
                printf("Thunderstorm\n");
                break;
            default:
                printf("Unknown\n");
                break;
        }

        switch (weatherPattern) {
            case CLEAR_SKIES:
                printf("Clear skies\n");
                break;
            case PARTLY_CLOUDY:
                printf("Partly cloudy\n");
                break;
            case OVERCAST:
                printf("Overcast\n");
                break;
            case STORMY:
                printf("Stormy\n");
                break;
            default:
                printf("Unknown\n");
                break;
        }

        switch (temperature) {
            case FREEZING:
                printf("Freezing\n");
                break;
            case COLD:
                printf("Cold\n");
                break;
            case MILD:
                printf("Mild\n");
                break;
            case WARM:
                printf("Warm\n");
                break;
            case HOT:
                printf("Hot\n");
                break;
            default:
                printf("Unknown\n");
                break;
        }

        printf("\n");

        weatherCondition = rand() % 4;
        weatherPattern = rand() % 4;
        temperature = rand() % 5;

        sleep(1);
    }

    return 0;
}