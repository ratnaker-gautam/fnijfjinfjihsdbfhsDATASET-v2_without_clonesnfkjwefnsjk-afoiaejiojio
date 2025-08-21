//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_type;

// Define the weather simulation parameters
#define NUM_DAYS 30
#define MAX_TEMP 30
#define MIN_TEMP 10
#define TEMP_RANGE (MAX_TEMP - MIN_TEMP)

// Generate a random weather type
weather_type generate_weather() {
    return rand() % 4;
}

// Generate a random temperature
int generate_temperature() {
    return MIN_TEMP + rand() % TEMP_RANGE;
}

// Print the weather forecast
void print_forecast(weather_type weather, int temperature) {
    switch (weather) {
        case SUNNY:
            printf("Sunny");
            break;
        case CLOUDY:
            printf("Cloudy");
            break;
        case RAINY:
            printf("Rainy");
            break;
        case STORMY:
            printf("Stormy");
            break;
    }
    printf(" with a temperature of %d degrees Celsius.\n", temperature);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the weather forecast for each day
    for (int i = 0; i < NUM_DAYS; i++) {
        weather_type weather = generate_weather();
        int temperature = generate_temperature();
        print_forecast(weather, temperature);
    }

    return 0;
}