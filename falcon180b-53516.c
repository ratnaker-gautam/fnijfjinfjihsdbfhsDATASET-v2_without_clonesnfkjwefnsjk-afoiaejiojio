//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the number of weather conditions
#define NUM_WEATHER_TYPES 5

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    STORMY
} WeatherType;

// Define the weather data structure
typedef struct {
    WeatherType currentWeather;
    int temperature;
    int humidity;
    int windSpeed;
} WeatherData;

// Function to generate random weather data
void generateRandomWeather(WeatherData* weatherData) {
    // Set the initial weather type to sunny
    weatherData->currentWeather = SUNNY;

    // Generate a random temperature between 50 and 90 degrees Fahrenheit
    weatherData->temperature = rand() % 41 + 50;

    // Generate a random humidity between 20 and 80 percent
    weatherData->humidity = rand() % 61;

    // Generate a random wind speed between 0 and 20 miles per hour
    weatherData->windSpeed = rand() % 21;
}

// Function to display the current weather conditions
void displayWeather(WeatherData* weatherData) {
    switch (weatherData->currentWeather) {
        case SUNNY:
            printf("The weather is sunny today.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy today.\n");
            break;
        case RAINY:
            printf("The weather is rainy today.\n");
            break;
        case SNOWY:
            printf("The weather is snowy today.\n");
            break;
        case STORMY:
            printf("The weather is stormy today.\n");
            break;
    }

    printf("The temperature is %d degrees Fahrenheit.\n", weatherData->temperature);
    printf("The humidity is %d percent.\n", weatherData->humidity);
    printf("The wind speed is %d miles per hour.\n", weatherData->windSpeed);
}

// Function to simulate a day of weather
void simulateDay(WeatherData* weatherData) {
    // Generate random weather data for the day
    generateRandomWeather(weatherData);

    // Display the current weather conditions
    displayWeather(weatherData);
}

// Function to simulate a week of weather
void simulateWeek(WeatherData* weatherData) {
    for (int i = 0; i < 7; i++) {
        simulateDay(weatherData);
    }
}

// Main function
int main() {
    srand(time(NULL));

    // Create the weather data structure
    WeatherData weatherData;

    // Simulate a week of weather
    simulateWeek(&weatherData);

    return 0;
}