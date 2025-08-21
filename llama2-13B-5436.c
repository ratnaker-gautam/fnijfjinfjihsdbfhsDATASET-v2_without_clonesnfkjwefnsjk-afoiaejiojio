//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
const int DAY_LENGTH = 24;
const int MAX_WEATHER = 5;
const char *WEATHER_TYPES[] = {"Sunny", "Rainy", "Cloudy", "Windy", "Stormy"};
int currentWeather = 0;
int currentTemperature = 20;
int currentHumidity = 60;

// Function to generate a surprise
void surprise(void) {
    int randomNumber = rand() % MAX_WEATHER;

    // Surprise! 😱
    if (randomNumber == 0) {
        currentWeather = WEATHER_TYPES[0]; // Sunny
    } else if (randomNumber == 1) {
        currentWeather = WEATHER_TYPES[1]; // Rainy
    } else if (randomNumber == 2) {
        currentWeather = WEATHER_TYPES[2]; // Cloudy
    } else if (randomNumber == 3) {
        currentWeather = WEATHER_TYPES[3]; // Windy
    } else {
        currentWeather = WEATHER_TYPES[4]; // Stormy
    }

    // Update current temperature and humidity
    currentTemperature = (rand() % 10) + 20;
    currentHumidity = (rand() % 10) + 60;
}

int main(void) {
    // Initialize weather
    surprise();

    // Print current weather
    printf("Today's weather is: %s\n", currentWeather);

    // Print current temperature and humidity
    printf("The current temperature is: %d degrees Celsius\n", currentTemperature);
    printf("The current humidity is: %d percent\n", currentHumidity);

    // Simulate a day
    for (int i = 0; i < DAY_LENGTH; i++) {
        // Update current weather, temperature, and humidity
        surprise();

        // Print current weather, temperature, and humidity
        printf("It's now %d degrees Celsius and %d percent humidity\n", currentTemperature, currentHumidity);
    }

    return 0;
}