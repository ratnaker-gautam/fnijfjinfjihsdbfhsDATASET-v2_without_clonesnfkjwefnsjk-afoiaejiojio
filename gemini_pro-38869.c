//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the probability of each weather condition
#define SUNNY_PROB 0.5
#define CLOUDY_PROB 0.25
#define RAINY_PROB 0.15
#define STORMY_PROB 0.1

// Generate a random number between 0 and 1
double rand_01() {
    return (double)rand() / RAND_MAX;
}

// Generate a random weather condition
int generate_weather() {
    double r = rand_01();
    if (r < SUNNY_PROB) {
        return SUNNY;
    } else if (r < SUNNY_PROB + CLOUDY_PROB) {
        return CLOUDY;
    } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINY_PROB) {
        return RAINY;
    } else {
        return STORMY;
    }
}

// Print the weather condition
void print_weather(int weather) {
    switch (weather) {
        case SUNNY:
            printf("The weather is sunny.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy.\n");
            break;
        case RAINY:
            printf("The weather is rainy.\n");
            break;
        case STORMY:
            printf("The weather is stormy.\n");
            break;
        default:
            printf("The weather is unknown.\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the weather forecast for the next 7 days
    int weather_forecast[7];
    for (int i = 0; i < 7; i++) {
        weather_forecast[i] = generate_weather();
    }

    // Print the weather forecast
    printf("The weather forecast for the next 7 days is:\n");
    for (int i = 0; i < 7; i++) {
        printf("Day %d: ", i + 1);
        print_weather(weather_forecast[i]);
    }

    return 0;
}