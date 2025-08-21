//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: light-weight
// A simple weather simulation program in C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
enum weather { SUNNY, CLOUDY, RAINY, SNOWY };

// Define the temperature range
enum temperature { COLD, MILD, WARM, HOT };

// Define the wind direction
enum wind { NORTH, SOUTH, EAST, WEST };

// Define the weather simulation function
void weather_simulation() {
    int weather_condition, temperature, wind_direction;

    // Generate a random weather condition
    weather_condition = rand() % 4;

    // Generate a random temperature
    temperature = rand() % 4;

    // Generate a random wind direction
    wind_direction = rand() % 4;

    // Print the weather report
    printf("Weather condition: ");
    switch (weather_condition) {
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
    }

    printf("Temperature: ");
    switch (temperature) {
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
    }

    printf("Wind direction: ");
    switch (wind_direction) {
        case NORTH:
            printf("North\n");
            break;
        case SOUTH:
            printf("South\n");
            break;
        case EAST:
            printf("East\n");
            break;
        case WEST:
            printf("West\n");
            break;
    }
}

// Main function
int main() {
    srand(time(NULL)); // Initialize random seed

    weather_simulation(); // Simulate weather

    return 0;
}