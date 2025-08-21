//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_condition;

// Define the weather simulation parameters
const int WEATHER_SIM_DAYS = 30; // Number of days to simulate
const float SUNNY_CHANCE = 0.6; // Chance of sunny weather
const float CLOUDY_CHANCE = 0.2; // Chance of cloudy weather
const float RAINY_CHANCE = 0.1; // Chance of rainy weather
const float STORMY_CHANCE = 0.1; // Chance of stormy weather

// Generate a random number between 0.0 and 1.0
float rand_float() {
    return (float)rand() / (float)RAND_MAX;
}

// Get a random weather condition
weather_condition get_random_weather() {
    float r = rand_float();
    if (r < SUNNY_CHANCE) {
        return SUNNY;
    } else if (r < SUNNY_CHANCE + CLOUDY_CHANCE) {
        return CLOUDY;
    } else if (r < SUNNY_CHANCE + CLOUDY_CHANCE + RAINY_CHANCE) {
        return RAINY;
    } else {
        return STORMY;
    }
}

// Simulate the weather for a number of days
void simulate_weather(int days) {
    for (int i = 0; i < days; i++) {
        weather_condition weather = get_random_weather();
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
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the weather for a number of days
    simulate_weather(WEATHER_SIM_DAYS);

    return 0;
}