//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: all-encompassing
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

// Define the weather struct
typedef struct {
    weather_condition condition;
    int temperature;
    int humidity;
} weather;

// Generate a random weather condition
weather generate_weather() {
    weather weather;

    // Get a random number from 0 to 3
    int random = rand() % 4;

    // Set the weather condition based on the random number
    switch (random) {
        case 0:
            weather.condition = SUNNY;
            break;
        case 1:
            weather.condition = CLOUDY;
            break;
        case 2:
            weather.condition = RAINING;
            break;
        case 3:
            weather.condition = SNOWING;
            break;
    }

    // Set the temperature and humidity based on the weather condition
    if (weather.condition == SUNNY) {
        weather.temperature = rand() % 30 + 10;
        weather.humidity = rand() % 50 + 20;
    } else if (weather.condition == CLOUDY) {
        weather.temperature = rand() % 20 + 10;
        weather.humidity = rand() % 60 + 30;
    } else if (weather.condition == RAINING) {
        weather.temperature = rand() % 15 + 10;
        weather.humidity = rand() % 70 + 40;
    } else if (weather.condition == SNOWING) {
        weather.temperature = rand() % 10 + 10;
        weather.humidity = rand() % 80 + 50;
    }

    // Return the weather
    return weather;
}

// Print the weather
void print_weather(weather weather) {
    // Print the weather condition
    printf("Weather: ");
    switch (weather.condition) {
        case SUNNY:
            printf("Sunny");
            break;
        case CLOUDY:
            printf("Cloudy");
            break;
        case RAINING:
            printf("Raining");
            break;
        case SNOWING:
            printf("Snowing");
            break;
    }

    // Print the temperature
    printf(", Temperature: %d degrees Celsius", weather.temperature);

    // Print the humidity
    printf(", Humidity: %d%%", weather.humidity);

    // Print a newline
    printf("\n");
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random weather
    weather weather = generate_weather();

    // Print the weather
    print_weather(weather);

    return 0;
}