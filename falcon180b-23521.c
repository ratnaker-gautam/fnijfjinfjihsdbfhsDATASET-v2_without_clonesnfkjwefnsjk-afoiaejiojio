//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the temperature range
#define MIN_TEMP -10
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 20

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Simulate the weather for 7 days
    for (int day = 1; day <= 7; day++) {
        int weather = rand() % 4; // Randomly choose a weather condition
        int temperature = MIN_TEMP + rand() % (MAX_TEMP - MIN_TEMP + 1); // Randomly choose a temperature
        int wind_speed = MIN_WIND_SPEED + rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1); // Randomly choose a wind speed
        int humidity = MIN_HUMIDITY + rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1); // Randomly choose a humidity

        // Print the weather forecast for the day
        printf("Day %d: ", day);
        switch (weather) {
            case SUNNY:
                printf("Sunny with a temperature of %d degrees Celsius, ", temperature);
                printf("a wind speed of %d km/h, and a humidity of %d%.\n", wind_speed, humidity);
                break;
            case CLOUDY:
                printf("Cloudy with a temperature of %d degrees Celsius, ", temperature);
                printf("a wind speed of %d km/h, and a humidity of %d%.\n", wind_speed, humidity);
                break;
            case RAINY:
                printf("Rainy with a temperature of %d degrees Celsius, ", temperature);
                printf("a wind speed of %d km/h, and a humidity of %d%.\n", wind_speed, humidity);
                break;
            case SNOWY:
                printf("Snowy with a temperature of %d degrees Celsius, ", temperature);
                printf("a wind speed of %d km/h, and a humidity of %d%.\n", wind_speed, humidity);
                break;
            default:
                printf("Unknown weather condition.\n");
                break;
        }
    }

    return 0;
}