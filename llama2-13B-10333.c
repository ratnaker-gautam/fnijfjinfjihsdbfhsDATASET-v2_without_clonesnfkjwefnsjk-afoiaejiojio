//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of weather conditions
#define WEATHER_CONDITIONS 10

// Define the weather conditions
typedef struct {
    char *name;
    float temperature;
    float humidity;
    float windSpeed;
} weather_condition_t;

weather_condition_t weatherConditions[WEATHER_CONDITIONS] = {
    {"Sunny", 22, 50, 2},
    {"Cloudy", 18, 80, 3},
    {"Rainy", 15, 90, 4},
    {"Thunderstorm", 12, 95, 5},
    {"Snowy", 0, 100, 6},
    {"Windy", 10, 70, 7},
    {"Hazy", 15, 60, 8},
    {"Foggy", 12, 80, 9},
    {"Stormy", 8, 90, 10}
};

// Define the current weather
weather_condition_t currentWeather;

// Define the simulation loop
int main() {
    srand(time(NULL));

    // Simulate the weather for 10 minutes
    for (int i = 0; i < 600; i++) {
        // Update the current weather
        updateWeather();

        // Print the current weather
        printWeather();

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}

// Update the current weather
void updateWeather() {
    // Choose a new weather condition randomly
    int newWeatherIndex = rand() % WEATHER_CONDITIONS;

    // Update the current weather
    currentWeather = weatherConditions[newWeatherIndex];
}

// Print the current weather
void printWeather() {
    printf("Current Weather: %s\n", currentWeather.name);
    printf("Temperature: %f degrees Celsius\n", currentWeather.temperature);
    printf("Humidity: %f percent\n", currentWeather.humidity);
    printf("Wind Speed: %f meters per second\n", currentWeather.windSpeed);
}