//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print the weather conditions
void printWeatherConditions(int temperature, int humidity, int windSpeed, int precipitation) {
    printf("The weather in the kingdom is as follows:\n");
    printf("Temperature: %d degrees\n", temperature);
    printf("Humidity: %d%%\n", humidity);
    printf("Wind Speed: %d mph\n", windSpeed);
    printf("Precipitation: %d mm\n", precipitation);
}

// Function to simulate the weather
void simulateWeather(int *temperature, int *humidity, int *windSpeed, int *precipitation) {
    // Simulate temperature changes
    *temperature += rand() % 10 - 5;
    if (*temperature < 0) {
        *temperature = 0;
    }

    // Simulate humidity changes
    *humidity += rand() % 10 - 5;
    if (*humidity < 0) {
        *humidity = 0;
    }

    // Simulate wind speed changes
    *windSpeed += rand() % 10 - 5;
    if (*windSpeed < 0) {
        *windSpeed = 0;
    }

    // Simulate precipitation changes
    *precipitation += rand() % 10 - 5;
    if (*precipitation < 0) {
        *precipitation = 0;
    }
}

int main() {
    srand(time(NULL));

    // Initialize weather variables
    int temperature = 50;
    int humidity = 50;
    int windSpeed = 5;
    int precipitation = 0;

    // Simulate weather changes for 24 hours
    for (int i = 0; i < 24; i++) {
        simulateWeather(&temperature, &humidity, &windSpeed, &precipitation);

        // Print weather conditions every hour
        if (i % 1 == 0) {
            printWeatherConditions(temperature, humidity, windSpeed, precipitation);
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}