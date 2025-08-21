//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather data structure
typedef struct Weather {
    double temperature;
    double humidity;
    double windSpeed;
    int precipitation;
} Weather;

// Generate random weather data
Weather generateWeather() {
    Weather weather;

    // Temperature
    weather.temperature = (double) (rand() % 40) + 10;

    // Humidity
    weather.humidity = (double) (rand() % 100) / 100;

    // Wind speed
    weather.windSpeed = (double) (rand() % 20) + 1;

    // Precipitation
    weather.precipitation = rand() % 10;

    return weather;
}

// Print weather data
void printWeather(Weather weather) {
    printf("Temperature: %.1f degrees Celsius\n", weather.temperature);
    printf("Humidity: %.2f%%\n", weather.humidity * 100);
    printf("Wind speed: %.1f m/s\n", weather.windSpeed);
    printf("Precipitation: %d%%\n", weather.precipitation);
}

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate weather data
    Weather weather = generateWeather();

    // Print weather data
    printWeather(weather);

    return 0;
}