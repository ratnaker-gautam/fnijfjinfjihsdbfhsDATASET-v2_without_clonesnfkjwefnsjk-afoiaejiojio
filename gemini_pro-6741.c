//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
enum Weather {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

// Define the probability of each weather condition
const float probabilities[] = {0.6, 0.3, 0.05, 0.05};

// Function to generate a random weather condition
enum Weather generate_weather() {
    // Get a random number between 0 and 1
    float r = (float)rand() / RAND_MAX;

    // Determine the weather condition based on the probabilities
    for (int i = 0; i < sizeof(probabilities) / sizeof(probabilities[0]); i++) {
        if (r < probabilities[i]) {
            return i;
        } else {
            r -= probabilities[i];
        }
    }

    // This shouldn't happen, but just in case...
    return SUNNY;
}

// Function to simulate a day of weather
void simulate_day() {
    // Generate a random weather condition
    enum Weather weather = generate_weather();

    // Print the weather condition
    switch (weather) {
        case SUNNY:
            printf("The weather is sunny today.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy today.\n");
            break;
        case RAINY:
            printf("The weather is rainy today.\n");
            break;
        case STORMY:
            printf("The weather is stormy today.\n");
            break;
    }
}

// Function to simulate a month of weather
void simulate_month() {
    // Simulate 30 days of weather
    for (int i = 0; i < 30; i++) {
        simulate_day();
    }
}

// Function to simulate a year of weather
void simulate_year() {
    // Simulate 12 months of weather
    for (int i = 0; i < 12; i++) {
        simulate_month();
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate a year of weather
    simulate_year();

    return 0;
}