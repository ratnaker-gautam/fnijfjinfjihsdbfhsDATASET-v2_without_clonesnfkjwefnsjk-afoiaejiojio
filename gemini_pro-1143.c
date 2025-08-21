//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define weather conditions
#define SUNNY 1
#define RAINY 2
#define CLOUDY 3
#define STORMY 4

// Define temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Generate a random weather condition
int get_weather_condition() {
    int condition = rand() % 4 + 1;
    return condition;
}

// Generate a random temperature
int get_temperature() {
    int temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    return temperature;
}

// Generate a random humidity
int get_humidity() {
    int humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    return humidity;
}

// Generate a random wind speed
int get_wind_speed() {
    int wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    return wind_speed;
}

// Print the weather forecast
void print_weather_forecast(int condition, int temperature, int humidity, int wind_speed) {
    char *condition_string;
    switch (condition) {
        case SUNNY:
            condition_string = "Sunny";
            break;
        case RAINY:
            condition_string = "Rainy";
            break;
        case CLOUDY:
            condition_string = "Cloudy";
            break;
        case STORMY:
            condition_string = "Stormy";
            break;
    }

    printf("The weather forecast for today is: %s, with a temperature of %d degrees Celsius, a humidity of %d%%, and a wind speed of %d km/h.\n", condition_string, temperature, humidity, wind_speed);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random weather condition
    int condition = get_weather_condition();

    // Generate a random temperature
    int temperature = get_temperature();

    // Generate a random humidity
    int humidity = get_humidity();

    // Generate a random wind speed
    int wind_speed = get_wind_speed();

    // Print the weather forecast
    print_weather_forecast(condition, temperature, humidity, wind_speed);

    return 0;
}