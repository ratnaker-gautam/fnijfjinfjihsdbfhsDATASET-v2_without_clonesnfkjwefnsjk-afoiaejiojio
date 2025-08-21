//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Enum for weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_t;

// Function to generate a random weather condition
weather_t generate_weather() {
    int r = rand() % 4;
    switch (r) {
        case 0:
            return SUNNY;
        case 1:
            return CLOUDY;
        case 2:
            return RAINY;
        case 3:
            return STORMY;
    }
}

// Function to print the weather forecast
void print_weather(weather_t weather) {
    switch (weather) {
        case SUNNY:
            printf("The weather forecast is sunny.\n");
            break;
        case CLOUDY:
            printf("The weather forecast is cloudy.\n");
            break;
        case RAINY:
            printf("The weather forecast is rainy.\n");
            break;
        case STORMY:
            printf("The weather forecast is stormy.\n");
            break;
    }
}

// Function to run the weather simulation
void run_simulation() {
    // Initialize the random seed
    srand(time(NULL));

    // Generate a random weather condition
    weather_t weather = generate_weather();

    // Print the weather forecast
    print_weather(weather);
}

// Main function
int main() {
    // Run the weather simulation
    run_simulation();

    return 0;
}