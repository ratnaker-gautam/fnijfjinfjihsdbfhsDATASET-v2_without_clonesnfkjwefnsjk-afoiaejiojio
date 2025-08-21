//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINING,
    SNOWING
} weather_condition;

// Define the weather simulation parameters
typedef struct {
    int temperature;
    weather_condition condition;
    int wind_speed;
    int humidity;
} weather_parameters;

// Initialize the weather simulation
void init_weather(weather_parameters *weather) {
    // Set the initial temperature
    weather->temperature = 20;

    // Set the initial weather condition
    weather->condition = SUNNY;

    // Set the initial wind speed
    weather->wind_speed = 10;

    // Set the initial humidity
    weather->humidity = 50;
}

// Update the weather simulation
void update_weather(weather_parameters *weather) {
    // Update the temperature
    weather->temperature += (rand() % 5) - 2;

    // Update the weather condition
    if (rand() % 100 < 20) {
        weather->condition = (weather_condition)(rand() % 4);
    }

    // Update the wind speed
    weather->wind_speed += (rand() % 5) - 2;

    // Update the humidity
    weather->humidity += (rand() % 5) - 2;
}

// Print the weather simulation
void print_weather(weather_parameters *weather) {
    printf("Temperature: %d degrees Celsius\n", weather->temperature);

    switch (weather->condition) {
        case SUNNY:
            printf("Weather condition: Sunny\n");
            break;
        case CLOUDY:
            printf("Weather condition: Cloudy\n");
            break;
        case RAINING:
            printf("Weather condition: Raining\n");
            break;
        case SNOWING:
            printf("Weather condition: Snowing\n");
            break;
    }

    printf("Wind speed: %d kilometers per hour\n", weather->wind_speed);
    printf("Humidity: %d percent\n", weather->humidity);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the weather simulation
    weather_parameters weather;
    init_weather(&weather);

    // Update the weather simulation 10 times
    for (int i = 0; i < 10; i++) {
        update_weather(&weather);
    }

    // Print the weather simulation
    print_weather(&weather);

    return 0;
}