//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define RAINY 1
#define SNOWY 2
#define WINDY 3

// Define the temperature range
#define MIN_TEMP -10
#define MAX_TEMP 40

// Define the wind speed range
#define MIN_WIND 0
#define MAX_WIND 100

// Define the time step
#define TIME_STEP 1

// Create a struct to store the weather data
typedef struct {
    int type;
    int temp;
    int wind;
} Weather;

// Create a function to generate a random weather condition
Weather generate_weather() {
    Weather weather;

    // Generate a random weather type
    weather.type = rand() % 4;

    // Generate a random temperature
    weather.temp = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;

    // Generate a random wind speed
    weather.wind = (rand() % (MAX_WIND - MIN_WIND + 1)) + MIN_WIND;

    return weather;
}

// Create a function to print the weather data
void print_weather(Weather weather) {
    switch (weather.type) {
        case SUNNY:
            printf("Sunny");
            break;
        case RAINY:
            printf("Rainy");
            break;
        case SNOWY:
            printf("Snowy");
            break;
        case WINDY:
            printf("Windy");
            break;
    }

    printf(", Temp: %d, Wind: %d\n", weather.temp, weather.wind);
}

// Create a function to simulate the weather
void simulate_weather(int num_days) {
    // Create an array to store the weather data
    Weather weather[num_days];

    // Generate the weather data
    for (int i = 0; i < num_days; i++) {
        weather[i] = generate_weather();
    }

    // Print the weather data
    for (int i = 0; i < num_days; i++) {
        printf("Day %d: ", i + 1);
        print_weather(weather[i]);
    }
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Simulate the weather for 10 days
    simulate_weather(10);

    return 0;
}