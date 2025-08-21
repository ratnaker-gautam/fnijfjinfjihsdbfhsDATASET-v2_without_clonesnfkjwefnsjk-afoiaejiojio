//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define RAINY 1
#define SNOWY 2
#define WINDY 3

// Define the temperature range
#define MIN_TEMP -10
#define MAX_TEMP 40

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Generate a random number between min and max
int rand_range(int min, int max) {
    return min + (rand() % (max - min + 1));
}

// Simulate the weather
void simulate_weather() {
    // Generate a random weather type
    int weather_type = rand_range(SUNNY, WINDY);

    // Generate a random temperature
    int temperature = rand_range(MIN_TEMP, MAX_TEMP);

    // Generate a random humidity
    int humidity = rand_range(MIN_HUMIDITY, MAX_HUMIDITY);

    // Generate a random wind speed
    int wind_speed = rand_range(MIN_WIND_SPEED, MAX_WIND_SPEED);

    // Print the weather conditions
    printf("Weather conditions:\n");
    printf("  Weather type: ");
    switch (weather_type) {
        case SUNNY:
            printf("Sunny");
            break;
        case RAINY:
            printf("Rainy");
            break;
        case SNOWY:
            printf("Snowy");
            break;
        case WINDY:
            printf("Windy");
            break;
    }
    printf("\n");
    printf("  Temperature: %d degrees Celsius\n", temperature);
    printf("  Humidity: %d%%\n", humidity);
    printf("  Wind speed: %d km/h\n", wind_speed);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate the weather 10 times
    for (int i = 0; i < 10; i++) {
        simulate_weather();
        printf("\n");
    }

    return 0;
}