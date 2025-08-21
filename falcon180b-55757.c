//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Function prototypes
void generate_weather(int *weather);
void print_weather(int weather);

int main() {
    srand(time(NULL));
    int weather;

    // Generate initial weather
    generate_weather(&weather);
    printf("The weather is currently ");
    print_weather(weather);
    printf("\n");

    // Simulate weather changes over time
    for (int i = 0; i < 24; i++) {
        generate_weather(&weather);
        printf("After %d hours, the weather has changed to ", i);
        print_weather(weather);
        printf("\n");
    }

    return 0;
}

// Generates random weather
void generate_weather(int *weather) {
    *weather = rand() % 4;
}

// Prints weather description
void print_weather(int weather) {
    switch (weather) {
        case SUNNY:
            printf("sunny\n");
            break;
        case CLOUDY:
            printf("cloudy\n");
            break;
        case RAINY:
            printf("rainy\n");
            break;
        case STORMY:
            printf("stormy\n");
            break;
    }
}