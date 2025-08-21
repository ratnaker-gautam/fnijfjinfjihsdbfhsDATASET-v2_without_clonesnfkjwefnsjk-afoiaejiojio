//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

// Define temperature ranges
#define COLD 0
#define MILD 1
#define WARM 2
#define HOT 3

// Define humidity ranges
#define DRY 0
#define HUMID 1
#define VERY_HUMID 2

// Define wind speed ranges
#define CALM 0
#define BREEZY 1
#define WINDY 2
#define GUSTY 3

// Define a struct to represent the current weather conditions
typedef struct {
    int condition;
    int temperature;
    int humidity;
    int wind_speed;
} weather_conditions;

// Function to generate a random weather condition
weather_conditions generate_weather() {
    weather_conditions conditions;

    // Generate a random condition
    conditions.condition = rand() % 4;

    // Generate a random temperature
    conditions.temperature = rand() % 4;

    // Generate a random humidity
    conditions.humidity = rand() % 3;

    // Generate a random wind speed
    conditions.wind_speed = rand() % 4;

    return conditions;
}

// Function to print the weather conditions
void print_weather(weather_conditions conditions) {
    switch (conditions.condition) {
        case SUNNY:
            printf("The weather is sunny.\n");
            break;
        case CLOUDY:
            printf("The weather is cloudy.\n");
            break;
        case RAINY:
            printf("The weather is rainy.\n");
            break;
        case STORMY:
            printf("The weather is stormy.\n");
            break;
    }

    switch (conditions.temperature) {
        case COLD:
            printf("The temperature is cold.\n");
            break;
        case MILD:
            printf("The temperature is mild.\n");
            break;
        case WARM:
            printf("The temperature is warm.\n");
            break;
        case HOT:
            printf("The temperature is hot.\n");
            break;
    }

    switch (conditions.humidity) {
        case DRY:
            printf("The humidity is dry.\n");
            break;
        case HUMID:
            printf("The humidity is humid.\n");
            break;
        case VERY_HUMID:
            printf("The humidity is very humid.\n");
            break;
    }

    switch (conditions.wind_speed) {
        case CALM:
            printf("The wind speed is calm.\n");
            break;
        case BREEZY:
            printf("The wind speed is breezy.\n");
            break;
        case WINDY:
            printf("The wind speed is windy.\n");
            break;
        case GUSTY:
            printf("The wind speed is gusty.\n");
            break;
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random weather condition
    weather_conditions conditions = generate_weather();

    // Print the weather conditions
    print_weather(conditions);

    return 0;
}