//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
typedef enum {
    SUNNY,
    CLOUDY,
    RAINING,
    SNOWING
} weather_type;

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 40

// Define the probability of each weather type
#define SUNNY_PROB 0.5
#define CLOUDY_PROB 0.3
#define RAINING_PROB 0.1
#define SNOWING_PROB 0.1

// Generate a random weather type
weather_type generate_weather() {
    double r = (double) rand() / (double) RAND_MAX;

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

// Generate a random temperature
int generate_temperature() {
    return MIN_TEMP + rand() % (MAX_TEMP - MIN_TEMP + 1);
}

// Print the weather forecast
void print_weather_forecast(weather_type weather, int temperature) {
    switch (weather) {
        case SUNNY:
            printf("The weather will be sunny today.\n");
            break;
        case CLOUDY:
            printf("The weather will be cloudy today.\n");
            break;
        case RAINING:
            printf("The weather will be raining today.\n");
            break;
        case SNOWING:
            printf("The weather will be snowing today.\n");
            break;
    }

    printf("The temperature will be %d degrees Celsius.\n", temperature);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the weather forecast
    weather_type weather = generate_weather();
    int temperature = generate_temperature();

    // Print the weather forecast
    print_weather_forecast(weather, temperature);

    return 0;
}