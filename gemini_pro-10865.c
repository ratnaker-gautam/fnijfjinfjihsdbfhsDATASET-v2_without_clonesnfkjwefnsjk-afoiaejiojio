//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 1
#define CLOUDY 2
#define RAINY 3
#define STORMY 4

// Define the probability of each weather condition
#define SUNNY_PROB 0.4
#define CLOUDY_PROB 0.3
#define RAINY_PROB 0.2
#define STORMY_PROB 0.1

// Define the number of days to simulate
#define NUM_DAYS 100

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate the weather for each day
    for (int i = 0; i < NUM_DAYS; i++) {
        // Generate a random number to determine the weather condition
        float r = (float) rand() / RAND_MAX;

        // Determine the weather condition based on the random number
        int weather;
        if (r < SUNNY_PROB) {
            weather = SUNNY;
        } else if (r < (SUNNY_PROB + CLOUDY_PROB)) {
            weather = CLOUDY;
        } else if (r < (SUNNY_PROB + CLOUDY_PROB + RAINY_PROB)) {
            weather = RAINY;
        } else {
            weather = STORMY;
        }

        // Print the weather condition for the day
        switch (weather) {
            case SUNNY:
                printf("Day %d: Sunny\n", i + 1);
                break;
            case CLOUDY:
                printf("Day %d: Cloudy\n", i + 1);
                break;
            case RAINY:
                printf("Day %d: Rainy\n", i + 1);
                break;
            case STORMY:
                printf("Day %d: Stormy\n", i + 1);
                break;
        }
    }

    return 0;
}