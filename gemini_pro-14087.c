//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Data structures
typedef struct {
    double temperature;
    double humidity;
    double pressure;
} WeatherData;

// Function declarations
WeatherData generateWeatherData();
void printWeatherData(WeatherData weatherData);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate weather data
    WeatherData weatherData = generateWeatherData();

    // Print weather data
    printWeatherData(weatherData);

    return 0;
}

// Function to generate weather data
WeatherData generateWeatherData() {
    WeatherData weatherData;

    // Generate temperature
    weatherData.temperature = (double)rand() / (double)RAND_MAX * 100.0;

    // Generate humidity
    weatherData.humidity = (double)rand() / (double)RAND_MAX * 100.0;

    // Generate pressure
    weatherData.pressure = (double)rand() / (double)RAND_MAX * 1000.0;

    return weatherData;
}

// Function to print weather data
void printWeatherData(WeatherData weatherData) {
    printf("Temperature: %.2f degrees Celsius\n", weatherData.temperature);
    printf("Humidity: %.2f%%\n", weatherData.humidity);
    printf("Pressure: %.2f millibars\n", weatherData.pressure);
}