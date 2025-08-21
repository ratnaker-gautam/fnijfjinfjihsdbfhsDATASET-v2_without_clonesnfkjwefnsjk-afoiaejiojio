//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_type;

// Define the weather data structure
typedef struct {
    weather_type type;
    float temperature;
    float humidity;
    float wind_speed;
    float precipitation;
} weather_data;

// Generate a random weather data structure
weather_data generate_weather_data() {
    // Initialize the weather data structure
    weather_data data;

    // Generate a random weather type
    data.type = rand() % 4;

    // Generate a random temperature
    data.temperature = (float) (rand() % 30 + 10);

    // Generate a random humidity
    data.humidity = (float) (rand() % 100 + 1) / 100.0f;

    // Generate a random wind speed
    data.wind_speed = (float) (rand() % 10 + 1);

    // Generate a random precipitation
    data.precipitation = (float) (rand() % 100 + 1) / 100.0f;

    // Return the weather data structure
    return data;
}

// Print the weather data
void print_weather_data(weather_data data) {
    // Print the weather type
    printf("Weather type: ");
    switch (data.type) {
        case SUNNY:
            printf("Sunny");
            break;
        case CLOUDY:
            printf("Cloudy");
            break;
        case RAINY:
            printf("Rainy");
            break;
        case STORMY:
            printf("Stormy");
            break;
    }
    printf("\n");

    // Print the temperature
    printf("Temperature: %.1f degrees Celsius\n", data.temperature);

    // Print the humidity
    printf("Humidity: %.1f%%\n", data.humidity * 100.0f);

    // Print the wind speed
    printf("Wind speed: %.1f m/s\n", data.wind_speed);

    // Print the precipitation
    printf("Precipitation: %.1f mm\n", data.precipitation);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random weather data structure
    weather_data data = generate_weather_data();

    // Print the weather data
    print_weather_data(data);

    return 0;
}