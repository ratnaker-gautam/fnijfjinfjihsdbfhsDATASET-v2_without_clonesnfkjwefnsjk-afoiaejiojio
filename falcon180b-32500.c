//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: decentralized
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
#define MAX_WIND 20

int main() {
    int weather;
    int temp;
    int wind;
    srand(time(NULL));

    // Initialize the weather conditions
    weather = rand() % 4;

    // Initialize the temperature
    temp = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

    // Initialize the wind speed
    wind = rand() % (MAX_WIND - MIN_WIND + 1) + MIN_WIND;

    printf("The weather today is ");

    switch (weather) {
        case SUNNY:
            printf("sunny with a temperature of %d degrees Celsius and a wind speed of %d km/h.\n", temp, wind);
            break;
        case CLOUDY:
            printf("cloudy with a temperature of %d degrees Celsius and a wind speed of %d km/h.\n", temp, wind);
            break;
        case RAINY:
            printf("rainy with a temperature of %d degrees Celsius and a wind speed of %d km/h.\n", temp, wind);
            break;
        case SNOWY:
            printf("snowy with a temperature of %d degrees Celsius and a wind speed of %d km/h.\n", temp, wind);
            break;
    }

    return 0;
}