//Falcon2-11B DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

// Struct for weather data
typedef struct {
    int temperature;
    int humidity;
    int pressure;
    int windSpeed;
    char windDirection[20];
} Weather;

// Function to simulate weather for a week
void simulateWeather(Weather* weather) {
    // Initialize weather variables
    weather->temperature = 20;
    weather->humidity = 50;
    weather->pressure = 1013.25;
    weather->windSpeed = 10;
    strcpy(weather->windDirection, "North");

    // Simulate weather for a week
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        for (int j = 0; j < HOURS_IN_DAY; j++) {
            for (int k = 0; k < MINUTES_IN_HOUR; k++) {
                for (int l = 0; l < SECONDS_IN_MINUTE; l++) {
                    // Simulate temperature change
                    weather->temperature = (rand() % 10) + weather->temperature;

                    // Simulate wind direction change
                    if (rand() % 2 == 0) {
                        strcpy(weather->windDirection, "North");
                    } else if (rand() % 2 == 0) {
                        strcpy(weather->windDirection, "East");
                    } else if (rand() % 2 == 0) {
                        strcpy(weather->windDirection, "South");
                    } else if (rand() % 2 == 0) {
                        strcpy(weather->windDirection, "West");
                    } else {
                        strcpy(weather->windDirection, "North");
                    }
                }
            }
        }
    }
}

int main() {
    // Simulate weather for a week
    Weather weather;
    simulateWeather(&weather);

    // Print weather data
    printf("Temperature: %d\n", weather.temperature);
    printf("Humidity: %d\n", weather.humidity);
    printf("Pressure: %d\n", weather.pressure);
    printf("Wind Speed: %d\n", weather.windSpeed);
    printf("Wind Direction: %s\n", weather.windDirection);

    return 0;
}