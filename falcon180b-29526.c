//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables for weather simulation
int temperature;
int humidity;
int windSpeed;
int precipitation;
int cloudCoverage;

// Function to initialize weather conditions
void initializeWeather() {
    srand(time(NULL));
    temperature = rand() % 31 + 50;
    humidity = rand() % 101;
    windSpeed = rand() % 11 + 5;
    precipitation = rand() % 2;
    cloudCoverage = rand() % 101;
}

// Function to print weather conditions
void printWeather() {
    printf("Temperature: %d degrees\n", temperature);
    printf("Humidity: %d%%\n", humidity);
    printf("Wind Speed: %d mph\n", windSpeed);
    if (precipitation) {
        printf("Precipitation: Yes\n");
    } else {
        printf("Precipitation: No\n");
    }
    printf("Cloud Coverage: %d%%\n", cloudCoverage);
}

// Function to update weather conditions
void updateWeather() {
    temperature += rand() % 5 - 2;
    humidity += rand() % 11 - 5;
    windSpeed += rand() % 5 - 2;
    precipitation =!precipitation;
    cloudCoverage += rand() % 11 - 5;
}

// Main function for weather simulation
int main() {
    initializeWeather();
    int hour = 0;
    while (hour < 24) {
        printWeather();
        updateWeather();
        hour++;
        sleep(1);
    }
    return 0;
}