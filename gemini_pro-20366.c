//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the temperature range
#define MIN_TEMP -20
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Initialize the weather simulation
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random weather condition
    int weather_condition = rand() % 4;

    // Generate a random temperature
    int temperature = MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1));

    // Generate a random wind speed
    int wind_speed = MIN_WIND_SPEED + (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1));

    // Generate a random humidity
    int humidity = MIN_HUMIDITY + (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1));

    // Print the weather simulation
    printf("Weather Simulation:\n");
    printf("    Weather Condition: ");
    switch (weather_condition) {
        case SUNNY:
            printf("Sunny");
            break;
        case CLOUDY:
            printf("Cloudy");
            break;
        case RAINY:
            printf("Rainy");
            break;
        case SNOWY:
            printf("Snowy");
            break;
    }
    printf("\n");
    printf("    Temperature: %d degrees Celsius\n", temperature);
    printf("    Wind Speed: %d kilometers per hour\n", wind_speed);
    printf("    Humidity: %d percent\n", humidity);

    return 0;
}