//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Create a data structure to represent the weather
typedef struct Weather {
    int temperature;
    int humidity;
    int windSpeed;
    char *description;
} Weather;

// Create a function to generate random weather data
Weather generateWeather() {
    Weather weather;

    // Generate a random temperature between -20 and 40 degrees Celsius
    weather.temperature = rand() % 61 - 20;

    // Generate a random humidity between 0 and 100 percent
    weather.humidity = rand() % 101;

    // Generate a random wind speed between 0 and 100 kilometers per hour
    weather.windSpeed = rand() % 101;

    // Generate a random description of the weather
    char *descriptions[] = {"Sunny", "Partly Cloudy", "Cloudy", "Rainy", "Snowy"};
    weather.description = descriptions[rand() % 5];

    return weather;
}

// Create a function to print the weather data
void printWeather(Weather weather) {
    printf("Temperature: %d degrees Celsius\n", weather.temperature);
    printf("Humidity: %d percent\n", weather.humidity);
    printf("Wind speed: %d kilometers per hour\n", weather.windSpeed);
    printf("Description: %s\n", weather.description);
}

// Create a function to simulate the weather for a given number of days
void simulateWeather(int numDays) {
    for (int i = 0; i < numDays; i++) {
        // Generate random weather data for the current day
        Weather weather = generateWeather();

        // Print the weather data for the current day
        printf("Day %d:\n", i + 1);
        printWeather(weather);

        // Wait for a random amount of time between 1 and 5 seconds before generating the weather data for the next day
        sleep(rand() % 5 + 1);
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate the weather for 10 days
    simulateWeather(10);

    return 0;
}