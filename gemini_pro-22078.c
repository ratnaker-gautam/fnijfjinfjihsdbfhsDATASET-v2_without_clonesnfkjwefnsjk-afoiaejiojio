//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather conditions
#define SUNNY 1
#define RAINY 2
#define CLOUDY 3
#define STORMY 4
#define SNOWY 5

// Temperature ranges
#define COLD_MIN -20
#define COLD_MAX 10
#define MILD_MIN 10
#define MILD_MAX 25
#define WARM_MIN 25
#define WARM_MAX 35
#define HOT_MIN 35
#define HOT_MAX 45

// Precipitation chances
#define SUNNY_PRECIP_CHANCE 0
#define RAINY_PRECIP_CHANCE 100
#define CLOUDY_PRECIP_CHANCE 50
#define STORMY_PRECIP_CHANCE 75
#define SNOWY_PRECIP_CHANCE 25

// Function to generate a random number between two values
int random_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random weather condition
int random_weather() {
    int r = random_range(0, 100);

    if (r < SUNNY_PRECIP_CHANCE) {
        return SUNNY;
    } else if (r < RAINY_PRECIP_CHANCE) {
        return RAINY;
    } else if (r < CLOUDY_PRECIP_CHANCE) {
        return CLOUDY;
    } else if (r < STORMY_PRECIP_CHANCE) {
        return STORMY;
    } else {
        return SNOWY;
    }
}

// Function to generate a random temperature
int random_temperature(int min, int max) {
    return random_range(min, max);
}

// Function to print the weather conditions
void print_weather(int weather, int temperature) {
    switch (weather) {
        case SUNNY:
            printf("The weather is sunny today.\n");
            break;
        case RAINY:
            printf("The weather is rainy today.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy today.\n");
            break;
        case STORMY:
            printf("The weather is stormy today.\n");
            break;
        case SNOWY:
            printf("The weather is snowy today.\n");
            break;
    }

    printf("The temperature is %d degrees Celsius.\n", temperature);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random weather condition and temperature
    int weather = random_weather();
    int temperature = random_temperature(COLD_MIN, HOT_MAX);

    // Print the weather conditions
    print_weather(weather, temperature);

    return 0;
}