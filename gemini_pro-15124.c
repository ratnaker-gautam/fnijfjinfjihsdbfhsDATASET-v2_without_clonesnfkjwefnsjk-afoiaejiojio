//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather data structure
typedef struct Weather {
    double temperature;
    double humidity;
    double pressure;
    double windspeed;
    double rainfall;
} Weather;

// Create a function to generate random weather data
Weather generateWeather() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate random weather data
    Weather weather;
    weather.temperature = (double)rand() / RAND_MAX * 100;
    weather.humidity = (double)rand() / RAND_MAX * 100;
    weather.pressure = (double)rand() / RAND_MAX * 1000;
    weather.windspeed = (double)rand() / RAND_MAX * 100;
    weather.rainfall = (double)rand() / RAND_MAX * 100;

    // Return the weather data
    return weather;
}

// Create a function to print the weather data
void printWeather(Weather weather) {
    printf("Temperature: %f degrees Celsius\n", weather.temperature);
    printf("Humidity: %f%%\n", weather.humidity);
    printf("Pressure: %f millibars\n", weather.pressure);
    printf("Wind speed: %f kilometers per hour\n", weather.windspeed);
    printf("Rainfall: %f millimeters\n", weather.rainfall);
}

// Create a function to simulate the weather
void simulateWeather() {
    // Generate random weather data
    Weather weather = generateWeather();

    // Print the weather data
    printWeather(weather);
}

// Main function
int main() {
    // Simulate the weather
    simulateWeather();

    return 0;
}