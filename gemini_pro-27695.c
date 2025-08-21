//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINING 2
#define SNOWING 3

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Create a function to generate a random weather condition
int generate_weather() {
    // Get a random number between 0 and 3
    int random_number = rand() % 4;

    // Return the corresponding weather condition
    switch (random_number) {
        case 0:
            return SUNNY;
        case 1:
            return CLOUDY;
        case 2:
            return RAINING;
        case 3:
            return SNOWING;
        default:
            return SUNNY;
    }
}

// Create a function to generate a random temperature
int generate_temperature() {
    // Get a random number between MIN_TEMP and MAX_TEMP
    int random_number = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

    // Return the temperature
    return random_number;
}

// Create a function to print the weather conditions
void print_weather(int weather, int temperature) {
    // Print the weather condition
    switch (weather) {
        case SUNNY:
            printf("The weather is sunny.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy.\n");
            break;
        case RAINING:
            printf("The weather is raining.\n");
            break;
        case SNOWING:
            printf("The weather is snowing.\n");
            break;
        default:
            printf("The weather is unknown.\n");
            break;
    }

    // Print the temperature
    printf("The temperature is %d degrees Fahrenheit.\n", temperature);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the weather conditions
    int weather = generate_weather();

    // Generate the temperature
    int temperature = generate_temperature();

    // Print the weather conditions
    print_weather(weather, temperature);

    return 0;
}