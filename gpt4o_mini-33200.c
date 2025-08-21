//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -20
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    float temperature; // Temperature in Celsius
    float humidity;    // Humidity in percentage
    char condition[20]; // Weather condition
} Weather;

void generateWeather(Weather *weather) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate random weather data
    weather->temperature = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;
    weather->humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1));

    // Randomly assign a weather condition
    const char *conditions[] = {"Sunny", "Cloudy", "Rainy", "Stormy", "Snowy", "Foggy", "Windy"};
    int randomIndex = rand() % 7;
    snprintf(weather->condition, sizeof(weather->condition), "%s", conditions[randomIndex]);
}

void displayWeather(const Weather *weather) {
    printf("Weather Simulation:\n");
    printf("-------------------------------\n");
    printf("Temperature: %.1f°C\n", weather->temperature);
    printf("Humidity: %.1f%%\n", weather->humidity);
    printf("Condition: %s\n", weather->condition);
    printf("-------------------------------\n");
}

int main() {
    Weather currentWeather;

    printf("Welcome to the Weather Simulation Program!\n");
    printf("Generating random weather data...\n");

    // Generate random weather
    generateWeather(&currentWeather);

    // Display the generated weather
    displayWeather(&currentWeather);

    // Run a simple simulation of changes over days
    for (int day = 1; day <= 7; day++) {
        printf("Simulating weather for Day %d:\n", day);
        generateWeather(&currentWeather);
        displayWeather(&currentWeather);
        sleep(1); // Sleep for 1 second to simulate time passing
    }

    printf("Thank you for using the Weather Simulation Program!\n");
    return 0;
}