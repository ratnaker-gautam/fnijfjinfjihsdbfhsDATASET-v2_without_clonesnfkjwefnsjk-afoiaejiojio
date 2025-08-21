//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: immersive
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
#define MIN_WIND 0
#define MAX_WIND 50

// Define the precipitation range
#define MIN_PRECIP 0
#define MAX_PRECIP 100

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    int weather_condition = rand() % 4; // Generate a random weather condition
    int temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP; // Generate a random temperature within the temperature range
    int wind_speed = rand() % (MAX_WIND - MIN_WIND + 1) + MIN_WIND; // Generate a random wind speed within the wind speed range
    int precipitation = rand() % (MAX_PRECIP - MIN_PRECIP + 1) + MIN_PRECIP; // Generate a random precipitation within the precipitation range

    printf("The weather today is ");

    switch (weather_condition) {
        case SUNNY:
            printf("sunny with a high of %d degrees Celsius and a low of %d degrees Celsius.\n", temperature, temperature - 5);
            break;
        case CLOUDY:
            printf("cloudy with a high of %d degrees Celsius and a low of %d degrees Celsius.\n", temperature, temperature - 5);
            break;
        case RAINY:
            printf("rainy with a high of %d degrees Celsius and a low of %d degrees Celsius.\n", temperature, temperature - 5);
            printf("There is a %d%% chance of rain and the wind speed is %d km/h.\n", precipitation, wind_speed);
            break;
        case SNOWY:
            printf("snowy with a high of %d degrees Celsius and a low of %d degrees Celsius.\n", temperature, temperature - 5);
            printf("There is a %d%% chance of snow and the wind speed is %d km/h.\n", precipitation, wind_speed);
            break;
    }

    return 0;
}