//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: real-life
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
#define MAX_RAINFALL 10
#define MIN_RAINFALL 0
#define MAX_WIND_SPEED 10
#define MIN_WIND_SPEED 0

// Generate a random weather condition
weather_condition generate_weather_condition() {
    int random_number = rand() % 4;
    return (weather_condition)random_number;
}

// Generate a random temperature
int generate_temperature() {
    int random_number = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
    return random_number;
}

// Generate a random rainfall
int generate_rainfall() {
    int random_number = rand() % (MAX_RAINFALL - MIN_RAINFALL + 1) + MIN_RAINFALL;
    return random_number;
}

// Generate a random wind speed
int generate_wind_speed() {
    int random_number = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    return random_number;
}

// Print the weather forecast
void print_weather_forecast(weather_condition condition, int temperature, int rainfall, int wind_speed) {
    char *weather_condition_string;
    switch (condition) {
        case SUNNY:
            weather_condition_string = "Sunny";
            break;
        case CLOUDY:
            weather_condition_string = "Cloudy";
            break;
        case RAINY:
            weather_condition_string = "Rainy";
            break;
        case STORMY:
            weather_condition_string = "Stormy";
            break;
    }
    printf("The weather forecast for today is: %s, with a temperature of %d degrees Celsius, a rainfall of %d mm, and a wind speed of %d km/h.\n", weather_condition_string, temperature, rainfall, wind_speed);
}

// Main function
int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Generate the weather forecast for each day
    for (int i = 0; i < NUM_DAYS; i++) {
        weather_condition condition = generate_weather_condition();
        int temperature = generate_temperature();
        int rainfall = generate_rainfall();
        int wind_speed = generate_wind_speed();
        print_weather_forecast(condition, temperature, rainfall, wind_speed);
    }

    return 0;
}