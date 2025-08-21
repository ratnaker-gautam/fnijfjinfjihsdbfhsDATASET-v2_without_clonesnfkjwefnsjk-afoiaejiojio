//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define WEATHER_CYCLE_TIME 10

// Weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3
#define STORMY 4

// Weather changes
#define SUNNY_TO_CLOUDY 1
#define CLOUDY_TO_RAINY 2
#define RAINY_TO_SNOWY 3
#define SNOWY_TO_STORMY 4
#define STORMY_TO_SUNNY 5

int weather_type = SUNNY;
int weather_cycle_counter = 0;

void simulate_weather() {
    if (weather_cycle_counter == WEATHER_CYCLE_TIME) {
        int change_type = rand() % WEATHER_TYPES;
        switch (change_type) {
            case SUNNY_TO_CLOUDY:
                weather_type = CLOUDY;
                break;
            case CLOUDY_TO_RAINY:
                weather_type = RAINY;
                break;
            case RAINY_TO_SNOWY:
                weather_type = SNOWY;
                break;
            case SNOWY_TO_STORMY:
                weather_type = STORMY;
                break;
            case STORMY_TO_SUNNY:
                weather_type = SUNNY;
                break;
            default:
                break;
        }
        weather_cycle_counter = 0;
    } else {
        weather_cycle_counter++;
    }
}

int main() {
    srand(time(NULL));
    printf("Weather Simulation Example\n");
    while (1) {
        simulate_weather();
        printf("Current weather: ");
        switch (weather_type) {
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
            case STORMY:
                printf("Stormy\n");
                break;
            default:
                break;
        }
        sleep(1);
    }
    return 0;
}