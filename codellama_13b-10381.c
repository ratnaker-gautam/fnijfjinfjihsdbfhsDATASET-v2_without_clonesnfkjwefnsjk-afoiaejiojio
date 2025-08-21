//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: accurate
/*
 * Weather Simulation Example Program in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Structure to store weather data
struct Weather {
    float temperature;
    float humidity;
    float wind_speed;
    float wind_direction;
};

// Function to generate random weather data
void generate_weather_data(struct Weather *weather) {
    weather->temperature = (float)rand() / RAND_MAX * 100.0f;
    weather->humidity = (float)rand() / RAND_MAX * 100.0f;
    weather->wind_speed = (float)rand() / RAND_MAX * 100.0f;
    weather->wind_direction = (float)rand() / RAND_MAX * 360.0f;
}

// Function to calculate the UV index
float calculate_uv_index(struct Weather weather) {
    float uv_index = 0.0f;
    // Calculate UV index based on temperature and humidity
    uv_index = (weather.temperature + weather.humidity) / 2;
    // Calculate UV index based on wind speed
    uv_index = uv_index * weather.wind_speed;
    return uv_index;
}

// Function to display weather data
void display_weather_data(struct Weather weather) {
    printf("Temperature: %.2f\n", weather.temperature);
    printf("Humidity: %.2f\n", weather.humidity);
    printf("Wind Speed: %.2f\n", weather.wind_speed);
    printf("Wind Direction: %.2f\n", weather.wind_direction);
    printf("UV Index: %.2f\n", calculate_uv_index(weather));
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate random weather data
    struct Weather weather;
    generate_weather_data(&weather);

    // Display weather data
    display_weather_data(weather);

    return 0;
}