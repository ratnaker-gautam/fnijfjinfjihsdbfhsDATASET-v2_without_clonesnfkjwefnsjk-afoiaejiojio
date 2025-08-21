//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: inquisitive
/*
 * Weather Simulation Example Program
 * Inquistive Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a weather condition
typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
} weather_t;

// Function to generate a random weather condition
weather_t generate_weather() {
    weather_t weather;
    weather.temperature = rand() % 100;
    weather.humidity = rand() % 100;
    weather.wind_speed = rand() % 100;
    return weather;
}

// Function to print a weather condition
void print_weather(weather_t weather) {
    printf("Weather: Temperature = %d, Humidity = %d, Wind Speed = %d\n", weather.temperature, weather.humidity, weather.wind_speed);
}

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate a random weather condition
    weather_t weather = generate_weather();

    // Print the weather condition
    print_weather(weather);

    // Generate a new weather condition
    weather = generate_weather();

    // Print the new weather condition
    print_weather(weather);

    // Generate a new weather condition
    weather = generate_weather();

    // Print the new weather condition
    print_weather(weather);

    return 0;
}