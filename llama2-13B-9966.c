//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants for weather elements
#define WIND_SPEED_MIN 5
#define WIND_SPEED_MAX 20
#define TEMPERATURE_MIN 0
#define TEMPERATURE_MAX 30
#define HUMIDITY_MIN 0
#define HUMIDITY_MAX 100
#define PRESSURE_MIN 900
#define PRESSURE_MAX 1000

// Define a struct to hold weather data
struct weather {
    int temperature;
    int humidity;
    int pressure;
    int windSpeed;
};

// Function to generate random weather data
struct weather generate_weather() {
    int temperature = (int)((double)TEMPERATURE_MIN + (double)(TEMPERATURE_MAX - TEMPERATURE_MIN) * rand() / RAND_MAX);
    int humidity = (int)((double)HUMIDITY_MIN + (double)(HUMIDITY_MAX - HUMIDITY_MIN) * rand() / RAND_MAX);
    int pressure = (int)((double)PRESSURE_MIN + (double)(PRESSURE_MAX - PRESSURE_MIN) * rand() / RAND_MAX);
    int windSpeed = (int)((double)WIND_SPEED_MIN + (double)(WIND_SPEED_MAX - WIND_SPEED_MIN) * rand() / RAND_MAX);
    struct weather w;
    w.temperature = temperature;
    w.humidity = humidity;
    w.pressure = pressure;
    w.windSpeed = windSpeed;
    return w;
}

// Function to display weather data
void display_weather(struct weather w) {
    printf("Current weather conditions:\n");
    printf("Temperature: %d degrees Celsius\n", w.temperature);
    printf("Humidity: %d percentage\n", w.humidity);
    printf("Pressure: %d millibars\n", w.pressure);
    printf("Wind speed: %d km/h\n", w.windSpeed);
}

int main() {
    srand(time(NULL)); // seed random number generator

    // Generate weather data for 5 days
    struct weather weather_data[5];
    for (int i = 0; i < 5; i++) {
        weather_data[i] = generate_weather();
    }

    // Display weather data for each day
    for (int i = 0; i < 5; i++) {
        display_weather(weather_data[i]);
        printf("\n");
    }

    return 0;
}