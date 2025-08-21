//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define the probability of each weather condition
#define SUNNY_PROB 0.5
#define CLOUDY_PROB 0.3
#define RAINING_PROB 0.1
#define SNOWING_PROB 0.1

// Get a random weather condition
int get_weather() {
    double r = (double)rand() / (double)RAND_MAX;
    if (r < SUNNY_PROB) {
        return SUNNY;
    } else if (r < SUNNY_PROB + CLOUDY_PROB) {
        return CLOUDY;
    } else if (r < SUNNY_PROB + CLOUDY_PROB + RAINING_PROB) {
        return RAINING;
    } else {
        return SNOWING;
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
        case RAINING:
            printf("The weather is raining.\n");
            break;
        case SNOWING:
            printf("The weather is snowing.\n");
            break;
    }
}

// Simulate the weather for a given number of days
void simulate_weather(int days) {
    for (int i = 0; i < days; i++) {
        int weather = get_weather();
        print_weather(weather);
    }
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Simulate the weather for 30 days
    simulate_weather(30);

    return 0;
}