//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3
#define SNOWY 4

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the probability of each weather condition
#define SUNNY_PROB 0.5
#define CLOUDY_PROB 0.3
#define RAINY_PROB 0.1
#define STORMY_PROB 0.05
#define SNOWY_PROB 0.05

// Create a struct to store the weather data
typedef struct {
    int condition;
    int temperature;
    int humidity;
    int wind_speed;
} weather_t;

// Create a function to generate random weather data
weather_t generate_weather() {
    weather_t weather;

    // Generate a random weather condition
    weather.condition = rand() % 5;

    // Generate a random temperature
    weather.temperature = MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1));

    // Generate a random humidity
    weather.humidity = MIN_HUMIDITY + (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1));

    // Generate a random wind speed
    weather.wind_speed = MIN_WIND_SPEED + (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1));

    return weather;
}

// Create a function to print the weather data
void print_weather(weather_t weather) {
    switch (weather.condition) {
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
        case SNOWY:
            printf("The weather is snowy.\n");
            break;
    }

    printf("The temperature is %d degrees Celsius.\n", weather.temperature);
    printf("The humidity is %d percent.\n", weather.humidity);
    printf("The wind speed is %d kilometers per hour.\n", weather.wind_speed);
}

// Create a function to simulate the weather
void simulate_weather(int num_days) {
    weather_t weather;

    // Simulate the weather for each day
    for (int i = 0; i < num_days; i++) {
        // Generate random weather data
        weather = generate_weather();

        // Print the weather data
        print_weather(weather);

        // Wait for a day
        sleep(1);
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