//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
enum weather_condition {
    SUNNY,
    CLOUDY,
    RAINING,
    SNOWING
};

// Define the weather simulation parameters
#define WEATHER_INTERVAL 10  // The interval (in seconds) between weather updates
#define WEATHER_DURATION 600 // The duration (in seconds) of each weather condition

// Generate a random weather condition
enum weather_condition get_random_weather() {
    int random_number = rand() % 4;
    return random_number;
}

// Update the weather conditions
void update_weather(enum weather_condition *weather) {
    *weather = get_random_weather();
}

// Print the weather conditions
void print_weather(enum weather_condition weather) {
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

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the weather conditions
    enum weather_condition weather = SUNNY;

    // Start the weather simulation
    while (1) {
        // Update the weather conditions
        update_weather(&weather);

        // Print the weather conditions
        print_weather(weather);

        // Sleep for the weather interval
        sleep(WEATHER_INTERVAL);
    }

    return 0;
}