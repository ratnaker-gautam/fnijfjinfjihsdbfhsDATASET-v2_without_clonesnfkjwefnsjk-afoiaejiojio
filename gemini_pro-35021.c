//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to hold weather data
typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int precipitation;
} WeatherData;

// Function to generate random weather data
WeatherData generateWeatherData() {
    WeatherData data;

    // Set the temperature to a random value between -20 and 40 degrees Celsius
    data.temperature = rand() % 61 - 20;

    // Set the humidity to a random value between 0 and 100%
    data.humidity = rand() % 101;

    // Set the wind speed to a random value between 0 and 100 km/h
    data.windSpeed = rand() % 101;

    // Set the precipitation to a random value between 0 and 100 mm/h
    data.precipitation = rand() % 101;

    return data;
}

// Function to print weather data
void printWeatherData(WeatherData data) {
    printf("Temperature: %d degrees Celsius\n", data.temperature);
    printf("Humidity: %d%%\n", data.humidity);
    printf("Wind speed: %d km/h\n", data.windSpeed);
    printf("Precipitation: %d mm/h\n", data.precipitation);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate 100 sets of random weather data
    WeatherData data[100];
    for (int i = 0; i < 100; i++) {
        data[i] = generateWeatherData();
    }

    // Print the weather data
    for (int i = 0; i < 100; i++) {
        printf("Weather data set %d:\n", i + 1);
        printWeatherData(data[i]);
        printf("\n");
    }

    return 0;
}