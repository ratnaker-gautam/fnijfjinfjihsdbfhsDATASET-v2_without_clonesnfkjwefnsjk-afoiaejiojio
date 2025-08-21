//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: thoughtful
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
#define NUM_DAYS 30
#define MAX_TEMPERATURE 30
#define MIN_TEMPERATURE 10
#define MAX_WIND_SPEED 10
#define MIN_WIND_SPEED 0
#define PROB_RAINY_DAY 0.3
#define PROB_STORMY_DAY 0.1

// Generate a random weather condition
weather_condition generate_weather() {
    double r = (double)rand() / RAND_MAX;
    if (r < PROB_RAINY_DAY) {
        return RAINY;
    } else if (r < PROB_RAINY_DAY + PROB_STORMY_DAY) {
        return STORMY;
    } else {
        return CLOUDY;
    }
}

// Generate a random temperature
int generate_temperature() {
    return (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;
}

// Generate a random wind speed
int generate_wind_speed() {
    return (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) + MIN_WIND_SPEED;
}

// Print the weather forecast
void print_weather_forecast(int day, weather_condition condition, int temperature, int wind_speed) {
    printf("Day %d: ", day);
    switch (condition) {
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
    printf(", Temperature: %d degrees Celsius, Wind speed: %d km/h\n", temperature, wind_speed);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the weather forecast for each day
    for (int i = 0; i < NUM_DAYS; i++) {
        weather_condition condition = generate_weather();
        int temperature = generate_temperature();
        int wind_speed = generate_wind_speed();
        print_weather_forecast(i + 1, condition, temperature, wind_speed);
    }

    return 0;
}