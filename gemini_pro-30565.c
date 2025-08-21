//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a location
typedef struct {
    char name[50];
    double latitude;
    double longitude;
    double temperature;
    double humidity;
    double windSpeed;
    double windDirection;
    double precipitation;
} Location;

// Array of locations
Location locations[] = {
    {"New York City", 40.7127, -74.0059, 72.0, 60.0, 10.0, 270.0, 0.1},
    {"Los Angeles", 34.0522, -118.2437, 75.0, 50.0, 5.0, 180.0, 0.0},
    {"Chicago", 41.8781, -87.6298, 65.0, 70.0, 15.0, 225.0, 0.2},
    {"Houston", 29.7604, -95.3698, 80.0, 65.0, 10.0, 135.0, 0.1},
    {"Philadelphia", 39.9526, -75.1652, 70.0, 60.0, 10.0, 270.0, 0.1}
};

// Function to generate a random weather forecast
void generateForecast(Location *location) {
    // Set the seed for the random number generator
    srand(time(NULL));

    // Generate a random temperature
    location->temperature = (rand() % 20) + 60;

    // Generate a random humidity
    location->humidity = (rand() % 40) + 40;

    // Generate a random wind speed
    location->windSpeed = (rand() % 15) + 5;

    // Generate a random wind direction
    location->windDirection = (rand() % 360);

    // Generate a random precipitation
    location->precipitation = (rand() % 10) / 10.0;
}

// Function to print the weather forecast
void printForecast(Location *location) {
    printf("The weather forecast for %s is:\n", location->name);
    printf("Temperature: %.1f degrees Fahrenheit\n", location->temperature);
    printf("Humidity: %.1f%%\n", location->humidity);
    printf("Wind speed: %.1f mph\n", location->windSpeed);
    printf("Wind direction: %.1f degrees\n", location->windDirection);
    printf("Precipitation: %.1f inches\n", location->precipitation);
}

// Main function
int main() {
    // Generate a weather forecast for each location
    for (int i = 0; i < 5; i++) {
        generateForecast(&locations[i]);
    }

    // Print the weather forecast for each location
    for (int i = 0; i < 5; i++) {
        printForecast(&locations[i]);
        printf("\n");
    }

    return 0;
}