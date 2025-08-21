//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the weather conditions
int temperature = 20;
int humidity = 60;
int windSpeed = 10;
int precipitation = 0;

// Function to simulate the passage of time
void timeStep() {
    // Update the temperature
    temperature += (rand() % 3) - 1;

    // Update the humidity
    humidity += (rand() % 3) - 1;

    // Update the wind speed
    windSpeed += (rand() % 3) - 1;

    // Update the precipitation
    precipitation += (rand() % 3) - 1;
}

// Function to print the weather conditions
void printWeather() {
    printf("Temperature: %d degrees Celsius\n", temperature);
    printf("Humidity: %d%%\n", humidity);
    printf("Wind speed: %d km/h\n", windSpeed);
    printf("Precipitation: %d mm\n", precipitation);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Print the initial weather conditions
    printWeather();

    // Simulate the passage of time
    for (int i = 0; i < 100; i++) {
        timeStep();
    }

    // Print the final weather conditions
    printWeather();

    return 0;
}