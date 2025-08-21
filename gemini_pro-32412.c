//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_condition;

// Define the weather simulation parameters
#define NUM_DAYS 30
#define MAX_TEMP 100
#define MIN_TEMP 0
#define MAX_RAIN 100
#define MIN_RAIN 0
#define MAX_WIND 100
#define MIN_WIND 0

// Define the random number generator
#define RAND_MAX 0x7fffffff

// Generate a random weather condition
weather_condition generate_weather_condition() {
    int random_number = rand() % 100;
    if (random_number < 25) {
        return SUNNY;
    } else if (random_number < 50) {
        return CLOUDY;
    } else if (random_number < 75) {
        return RAINY;
    } else {
        return STORMY;
    }
}

// Generate a random temperature
int generate_temperature() {
    return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Generate a random amount of rain
int generate_rain() {
    return (rand() % (MAX_RAIN - MIN_RAIN + 1)) + MIN_RAIN;
}

// Generate a random amount of wind
int generate_wind() {
    return (rand() % (MAX_WIND - MIN_WIND + 1)) + MIN_WIND;
}

// Print the weather forecast
void print_weather_forecast(weather_condition condition, int temperature, int rain, int wind) {
    switch (condition) {
        case SUNNY:
            printf("The weather is sunny.");
            break;
        case CLOUDY:
            printf("The weather is cloudy.");
            break;
        case RAINY:
            printf("The weather is rainy.");
            break;
        case STORMY:
            printf("The weather is stormy.");
            break;
    }
    printf(" The temperature is %d degrees Fahrenheit.", temperature);
    if (rain > 0) {
        printf(" There is a %d%% chance of rain.", rain);
    }
    if (wind > 0) {
        printf(" The wind speed is %d miles per hour.", wind);
    }
    printf("\n");
}

// Simulate the weather for a given number of days
void simulate_weather(int num_days) {
    for (int i = 0; i < num_days; i++) {
        weather_condition condition = generate_weather_condition();
        int temperature = generate_temperature();
        int rain = generate_rain();
        int wind = generate_wind();
        print_weather_forecast(condition, temperature, rain, wind);
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the weather for 30 days
    simulate_weather(NUM_DAYS);

    return 0;
}