//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_condition_t;

// Define the weather simulation parameters
typedef struct {
    weather_condition_t condition;
    int temperature;
    int humidity;
    int wind_speed;
} weather_params_t;

// Generate a random weather condition
weather_condition_t generate_weather_condition() {
    int random_number = rand() % 4;
    switch (random_number) {
        case 0:
            return SUNNY;
        case 1:
            return CLOUDY;
        case 2:
            return RAINY;
        case 3:
            return STORMY;
        default:
            return SUNNY;
    }
}

// Generate random weather parameters
weather_params_t generate_weather_params() {
    weather_params_t params;
    params.condition = generate_weather_condition();
    params.temperature = rand() % 30 + 10;
    params.humidity = rand() % 100;
    params.wind_speed = rand() % 20 + 5;
    return params;
}

// Display the weather forecast
void display_weather_forecast(weather_params_t params) {
    printf("\nWeather Forecast:\n");
    switch (params.condition) {
        case SUNNY:
            printf("  Condition: Sunny\n");
            break;
        case CLOUDY:
            printf("  Condition: Cloudy\n");
            break;
        case RAINY:
            printf("  Condition: Rainy\n");
            break;
        case STORMY:
            printf("  Condition: Stormy\n");
            break;
    }
    printf("  Temperature: %d degrees Celsius\n", params.temperature);
    printf("  Humidity: %d%%\n", params.humidity);
    printf("  Wind Speed: %d km/h\n", params.wind_speed);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random weather forecast
    weather_params_t params = generate_weather_params();

    // Display the weather forecast
    display_weather_forecast(params);

    return 0;
}