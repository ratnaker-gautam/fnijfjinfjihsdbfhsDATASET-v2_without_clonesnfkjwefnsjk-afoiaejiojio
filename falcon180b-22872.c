//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define global variables
int temperature = 0;
int humidity = 0;
int windSpeed = 0;
int cloudCover = 0;
int precipitation = 0;

// Function to initialize weather conditions
void initWeather() {
    srand(time(NULL)); // Seed the random number generator with the current time
    temperature = rand() % 101; // Set temperature between 0 and 100
    humidity = rand() % 101; // Set humidity between 0 and 100
    windSpeed = rand() % 101; // Set wind speed between 0 and 100
    cloudCover = rand() % 101; // Set cloud cover between 0 and 100
    precipitation = rand() % 101; // Set precipitation between 0 and 100
}

// Function to display weather conditions
void displayWeather() {
    printf("Current weather conditions:\n");
    printf("Temperature: %d degrees\n", temperature);
    printf("Humidity: %d%%\n", humidity);
    printf("Wind speed: %d mph\n", windSpeed);
    printf("Cloud cover: %d%%\n", cloudCover);
    printf("Precipitation: %d%%\n", precipitation);
}

// Function to simulate weather changes
void simulateWeather() {
    if (temperature < 70) {
        temperature++;
        printf("The temperature is rising!\n");
    } else if (temperature > 70) {
        temperature--;
        printf("The temperature is dropping!\n");
    }
    if (humidity < 50) {
        humidity++;
        printf("The humidity is increasing!\n");
    } else if (humidity > 50) {
        humidity--;
        printf("The humidity is decreasing!\n");
    }
    if (windSpeed < 10) {
        windSpeed++;
        printf("The wind is picking up!\n");
    } else if (windSpeed > 10) {
        windSpeed--;
        printf("The wind is dying down!\n");
    }
    if (cloudCover < 50) {
        cloudCover++;
        printf("The clouds are rolling in!\n");
    } else if (cloudCover > 50) {
        cloudCover--;
        printf("The clouds are clearing up!\n");
    }
    if (precipitation < 50) {
        precipitation++;
        printf("It's starting to rain!\n");
    } else if (precipitation > 50) {
        precipitation--;
        printf("The rain is stopping!\n");
    }
}

// Main function
int main() {
    initWeather();
    while (1) {
        displayWeather();
        simulateWeather();
        printf("\nPress enter to refresh weather conditions...\n");
        getchar();
    }
    return 0;
}