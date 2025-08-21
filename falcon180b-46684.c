//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define the temperature range
#define MIN_TEMP -10
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 30

// Define the humidity range
#define MIN_HUMIDITY 20
#define MAX_HUMIDITY 90

// Define the chance of precipitation
#define CHANCE_OF_PRECIPITATION 30

int main() {
    srand(time(NULL));
    int weather = rand() % 4; // Generate a random weather condition
    int temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP; // Generate a random temperature
    int wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED; // Generate a random wind speed
    int humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY; // Generate a random humidity
    int chance_of_precipitation = rand() % 100; // Generate a random chance of precipitation

    if (weather == SUNNY) {
        printf("Today's weather is sunny with a high of %d degrees Celsius.\n", temperature);
    } else if (weather == CLOUDY) {
        printf("Today's weather is cloudy with a high of %d degrees Celsius.\n", temperature);
    } else if (weather == RAINY) {
        if (chance_of_precipitation < CHANCE_OF_PRECIPITATION) {
            printf("Today's weather is rainy with a high of %d degrees Celsius.\n", temperature);
        } else {
            printf("Today's weather is cloudy with a high of %d degrees Celsius.\n", temperature);
        }
    } else if (weather == STORMY) {
        printf("Today's weather is stormy with a high of %d degrees Celsius.\n", temperature);
    }

    printf("The current wind speed is %d km/h.\n", wind_speed);
    printf("The current humidity is %d%.\n", humidity);

    return 0;
}