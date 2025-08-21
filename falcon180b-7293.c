//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 6
#define WEATHER_RANDOM 4

// Weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define THUNDERSTORM 3
#define SNOWY 4
#define FOGGY 5

// Function prototypes
void print_weather(int weather_type);

int main() {
    srand(time(NULL));

    int weather_type = rand() % WEATHER_TYPES;

    printf("Today's weather is ");
    print_weather(weather_type);

    return 0;
}

void print_weather(int weather_type) {
    switch (weather_type) {
        case SUNNY:
            printf("sunny!\n");
            break;
        case CLOUDY:
            printf("cloudy.\n");
            break;
        case RAINY:
            printf("rainy.\n");
            break;
        case THUNDERSTORM:
            printf("thunderstorm!\n");
            break;
        case SNOWY:
            printf("snowy.\n");
            break;
        case FOGGY:
            printf("foggy.\n");
            break;
        default:
            printf("unknown weather type.\n");
            break;
    }
}