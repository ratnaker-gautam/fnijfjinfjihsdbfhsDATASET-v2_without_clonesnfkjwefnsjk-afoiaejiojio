//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define LOCATIONS 5

const char *locations[] = {
    "San Francisco",
    "New York",
    "Chicago",
    "Miami",
    "Seattle"
};

// Structure to hold weather data
typedef struct {
    float temperature; // in Celsius
    int humidity;      // in percentage
    float windSpeed;   // in km/h
} Weather;

// Function to generate random weather data
Weather generateWeather() {
    Weather w;
    w.temperature = (float)(rand() % 351 - 100) / 10; // -10.0 to 35.0
    w.humidity = rand() % 101; // 0 to 100
    w.windSpeed = (float)(rand() % 1501) / 10; // 0.0 to 150.0
    return w;
}

// Function to display weather data
void displayWeather(const char *location, Weather *weather) {
    printf("Weather Report for %s:\n", location);
    printf("Temperature: %.1f °C\n", weather->temperature);
    printf("Humidity: %d%%\n", weather->humidity);
    printf("Wind Speed: %.1f km/h\n\n", weather->windSpeed);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    printf("Welcome to the Weather Simulation Program!\n");
    printf("Generating the weekly weather report...\n\n");

    // Array to hold weather data for each location
    Weather weekWeather[LOCATIONS][DAYS];

    // Simulate weather for each location over a week
    for (int i = 0; i < LOCATIONS; i++) {
        for (int j = 0; j < DAYS; j++) {
            weekWeather[i][j] = generateWeather();
        }
    }

    // Display the weather report for each location
    for (int i = 0; i < LOCATIONS; i++) {
        printf("Week Weather Report for %s:\n", locations[i]);
        printf("---------------------------------\n");
        for (int j = 0; j < DAYS; j++) {
            printf("Day %d:\n", j + 1);
            displayWeather(locations[i], &weekWeather[i][j]);
        }
        printf("---------------------------------\n\n");
    }

    printf("Thank you for using the Weather Simulation Program!\n");
    printf("May your days be sunny and bright!\n");

    return 0;
}