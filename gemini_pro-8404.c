//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather data types
typedef enum {
    SUNNY,
    CLOUDY,
    RAINING,
    SNOWING
} weather_t;

typedef struct {
    weather_t weather;
    int temperature;
    int humidity;
    int wind_speed;
} weather_data_t;

// Function prototypes
weather_data_t generate_weather_data(void);
void print_weather_data(weather_data_t weather_data);

// Main function
int main(void) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate weather data
    weather_data_t weather_data = generate_weather_data();

    // Print the weather data
    print_weather_data(weather_data);

    return 0;
}

// Function to generate weather data
weather_data_t generate_weather_data(void) {
    // Create a weather data struct
    weather_data_t weather_data;

    // Generate a random weather type
    weather_data.weather = rand() % 4;

    // Generate a random temperature
    weather_data.temperature = rand() % 40;

    // Generate a random humidity
    weather_data.humidity = rand() % 100;

    // Generate a random wind speed
    weather_data.wind_speed = rand() % 20;

    // Return the weather data
    return weather_data;
}

// Function to print the weather data
void print_weather_data(weather_data_t weather_data) {
    // Print the weather type
    switch (weather_data.weather) {
        case SUNNY:
            printf("Weather: Sunny\n");
            break;
        case CLOUDY:
            printf("Weather: Cloudy\n");
            break;
        case RAINING:
            printf("Weather: Raining\n");
            break;
        case SNOWING:
            printf("Weather: Snowing\n");
            break;
    }

    // Print the temperature
    printf("Temperature: %d degrees Fahrenheit\n", weather_data.temperature);

    // Print the humidity
    printf("Humidity: %d%%\n", weather_data.humidity);

    // Print the wind speed
    printf("Wind speed: %d miles per hour\n", weather_data.wind_speed);
}