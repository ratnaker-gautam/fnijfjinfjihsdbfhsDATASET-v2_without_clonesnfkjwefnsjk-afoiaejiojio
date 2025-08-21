//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
enum weather {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
};

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Create a struct to store the weather data
typedef struct weather_data {
    enum weather condition;
    int temperature;
    int humidity;
    int wind_speed;
} weather_data;

// Create a function to generate random weather data
weather_data generate_weather_data() {
    weather_data data;

    // Generate a random weather condition
    data.condition = rand() % 4;

    // Generate a random temperature
    data.temperature = MIN_TEMP + (rand() % (MAX_TEMP - MIN_TEMP + 1));

    // Generate a random humidity
    data.humidity = MIN_HUMIDITY + (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1));

    // Generate a random wind speed
    data.wind_speed = MIN_WIND_SPEED + (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1));

    return data;
}

// Create a function to print the weather data
void print_weather_data(weather_data data) {
    // Print the weather condition
    switch (data.condition) {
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

    // Print the temperature
    printf("The temperature is %d degrees Fahrenheit.\n", data.temperature);

    // Print the humidity
    printf("The humidity is %d%%.\n", data.humidity);

    // Print the wind speed
    printf("The wind speed is %d mph.\n", data.wind_speed);
}

// Create a function to simulate the weather
void simulate_weather() {
    // Generate some random weather data
    weather_data data = generate_weather_data();

    // Print the weather data
    print_weather_data(data);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the weather
    simulate_weather();

    return 0;
}