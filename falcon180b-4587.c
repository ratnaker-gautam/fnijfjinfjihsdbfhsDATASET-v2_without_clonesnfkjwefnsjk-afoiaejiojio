//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the weather conditions
#define CLEAR 1
#define CLOUDY 2
#define RAINY 3
#define SNOWY 4

// Define the wind speed
#define CALM 1
#define BREEZY 2
#define WINDY 3
#define GUSTY 4

// Define the temperature scale
#define FREEZING 32
#define COLD 50
#define MILD 70
#define WARM 80
#define HOT 90

// Define the weather patterns
void clear(int temperature) {
    printf("The weather is clear today with a temperature of %d degrees Fahrenheit.\n", temperature);
}

void cloudy(int temperature) {
    printf("The weather is cloudy today with a temperature of %d degrees Fahrenheit.\n", temperature);
}

void rainy(int temperature) {
    printf("The weather is rainy today with a temperature of %d degrees Fahrenheit.\n", temperature);
}

void snowy(int temperature) {
    printf("The weather is snowy today with a temperature of %d degrees Fahrenheit.\n", temperature);
}

// Define the wind patterns
void calm(int wind) {
    printf("The wind is calm today.\n");
}

void breezy(int wind) {
    printf("The wind is breezy today.\n");
}

void windy(int wind) {
    printf("The wind is windy today.\n");
}

void gusty(int wind) {
    printf("The wind is gusty today.\n");
}

// Define the temperature patterns
void freezing(int temperature) {
    printf("It's freezing outside with a temperature of %d degrees Fahrenheit.\n", temperature);
}

void cold(int temperature) {
    printf("It's cold outside with a temperature of %d degrees Fahrenheit.\n", temperature);
}

void mild(int temperature) {
    printf("It's mild outside with a temperature of %d degrees Fahrenheit.\n", temperature);
}

void warm(int temperature) {
    printf("It's warm outside with a temperature of %d degrees Fahrenheit.\n", temperature);
}

void hot(int temperature) {
    printf("It's hot outside with a temperature of %d degrees Fahrenheit.\n", temperature);
}

// Define the main function
int main() {
    int weather, temperature, wind;
    srand(time(NULL));

    // Simulate the weather
    weather = rand() % 4; // Generate a random number between 0 and 3
    temperature = rand() % 5; // Generate a random number between 0 and 4
    wind = rand() % 4; // Generate a random number between 0 and 3

    // Display the weather
    switch (weather) {
        case CLEAR:
            clear(temperature);
            break;
        case CLOUDY:
            cloudy(temperature);
            break;
        case RAINY:
            rainy(temperature);
            break;
        case SNOWY:
            snowy(temperature);
            break;
    }

    // Display the wind
    switch (wind) {
        case CALM:
            calm(temperature);
            break;
        case BREEZY:
            breezy(temperature);
            break;
        case WINDY:
            windy(temperature);
            break;
        case GUSTY:
            gusty(temperature);
            break;
    }

    // Display the temperature
    switch (temperature) {
        case FREEZING:
            freezing(temperature);
            break;
        case COLD:
            cold(temperature);
            break;
        case MILD:
            mild(temperature);
            break;
        case WARM:
            warm(temperature);
            break;
        case HOT:
            hot(temperature);
            break;
    }

    return 0;
}