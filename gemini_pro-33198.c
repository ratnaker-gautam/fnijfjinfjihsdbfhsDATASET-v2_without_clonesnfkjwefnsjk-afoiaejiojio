//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: immersive
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINING,
    SNOWING
} weather_condition;

// Define the temperature range
#define MIN_TEMP -20
#define MAX_TEMP 40

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the cloud coverage range
#define MIN_CLOUD_COVERAGE 0
#define MAX_CLOUD_COVERAGE 100

// Define the snow depth range
#define MIN_SNOW_DEPTH 0
#define MAX_SNOW_DEPTH 100

// Define the visibility range
#define MIN_VISIBILITY 0
#define MAX_VISIBILITY 100

// Define the weather simulation function
void simulate_weather(weather_condition *weather, int *temperature, int *humidity, int *wind_speed, int *cloud_coverage, int *snow_depth, int *visibility) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random weather condition
    *weather = rand() % 4;

    // Generate a random temperature
    *temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;

    // Generate a random humidity
    *humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;

    // Generate a random wind speed
    *wind_speed = (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) + MIN_WIND_SPEED;

    // Generate a random cloud coverage
    *cloud_coverage = (rand() % (MAX_CLOUD_COVERAGE - MIN_CLOUD_COVERAGE + 1)) + MIN_CLOUD_COVERAGE;

    // Generate a random snow depth
    *snow_depth = (rand() % (MAX_SNOW_DEPTH - MIN_SNOW_DEPTH + 1)) + MIN_SNOW_DEPTH;

    // Generate a random visibility
    *visibility = (rand() % (MAX_VISIBILITY - MIN_VISIBILITY + 1)) + MIN_VISIBILITY;
}

// Define the main function
int main() {
    // Declare the weather variables
    weather_condition weather;
    int temperature;
    int humidity;
    int wind_speed;
    int cloud_coverage;
    int snow_depth;
    int visibility;

    // Simulate the weather
    simulate_weather(&weather, &temperature, &humidity, &wind_speed, &cloud_coverage, &snow_depth, &visibility);

    // Print the weather report
    printf("The current weather is: ");
    switch (weather) {
        case SUNNY:
            printf("sunny");
            break;
        case CLOUDY:
            printf("cloudy");
            break;
        case RAINING:
            printf("raining");
            break;
        case SNOWING:
            printf("snowing");
            break;
    }
    printf("\n");

    printf("The current temperature is: %d degrees Celsius\n", temperature);
    printf("The current humidity is: %d%%\n", humidity);
    printf("The current wind speed is: %d km/h\n", wind_speed);
    printf("The current cloud coverage is: %d%%\n", cloud_coverage);
    printf("The current snow depth is: %d cm\n", snow_depth);
    printf("The current visibility is: %d km\n", visibility);

    return 0;
}