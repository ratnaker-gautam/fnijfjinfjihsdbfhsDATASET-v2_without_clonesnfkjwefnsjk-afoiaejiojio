//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Number of days to simulate
#define DAYS 30

// Range of temperatures to simulate
#define MIN_TEMP 0
#define MAX_TEMP 100

// Range of humidity levels to simulate
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Range of wind speeds to simulate
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 10

// Array to store the simulated weather data
float weather_data[DAYS][3];

// Function to generate a random number between two values
float rand_range(float min, float max) {
    return min + (max - min) * ((float)rand() / RAND_MAX);
}

// Function to simulate the weather for a single day
void simulate_day(float weather_data[3]) {
    // Generate random values for temperature, humidity, and wind speed
    weather_data[0] = rand_range(MIN_TEMP, MAX_TEMP);
    weather_data[1] = rand_range(MIN_HUMIDITY, MAX_HUMIDITY);
    weather_data[2] = rand_range(MIN_WIND_SPEED, MAX_WIND_SPEED);
}

// Function to print the weather data
void print_weather_data(float weather_data[DAYS][3]) {
    for (int i = 0; i < DAYS; i++) {
        printf("Day %d: Temperature: %.1f, Humidity: %.1f, Wind speed: %.1f\n", i + 1, weather_data[i][0], weather_data[i][1], weather_data[i][2]);
    }
}

int main(void) {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the weather for each day
    for (int i = 0; i < DAYS; i++) {
        simulate_day(weather_data[i]);
    }

    // Print the weather data
    print_weather_data(weather_data);

    return 0;
}