//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
// Post-apocalyptic Weather Simulation
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define MAX_TEMP 200
#define MIN_TEMP -50
#define MAX_PRESSURE 1000
#define MIN_PRESSURE 100
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_RAINFALL 100
#define MIN_RAINFALL 0
#define MAX_SNOWFALL 100
#define MIN_SNOWFALL 0

// Define struct for weather data
typedef struct {
    int temperature;
    int pressure;
    int humidity;
    int rainfall;
    int snowfall;
} WeatherData;

// Function to generate random weather data
WeatherData generateWeatherData() {
    WeatherData weather;
    weather.temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
    weather.pressure = (rand() % (MAX_PRESSURE - MIN_PRESSURE + 1)) + MIN_PRESSURE;
    weather.humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;
    weather.rainfall = (rand() % (MAX_RAINFALL - MIN_RAINFALL + 1)) + MIN_RAINFALL;
    weather.snowfall = (rand() % (MAX_SNOWFALL - MIN_SNOWFALL + 1)) + MIN_SNOWFALL;
    return weather;
}

// Function to print weather data
void printWeatherData(WeatherData weather) {
    printf("Temperature: %d\n", weather.temperature);
    printf("Pressure: %d\n", weather.pressure);
    printf("Humidity: %d\n", weather.humidity);
    printf("Rainfall: %d\n", weather.rainfall);
    printf("Snowfall: %d\n", weather.snowfall);
}

int main() {
    // Generate random weather data
    WeatherData weather = generateWeatherData();

    // Print weather data
    printWeatherData(weather);

    return 0;
}