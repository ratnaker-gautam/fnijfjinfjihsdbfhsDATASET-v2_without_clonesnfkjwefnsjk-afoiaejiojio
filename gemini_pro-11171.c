//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY
} weather_condition;

// Define the weather forecast structure
typedef struct {
    weather_condition condition;
    int temperature;
    int humidity;
    int wind_speed;
} weather_forecast;

// Generate a random weather forecast
weather_forecast generate_weather_forecast() {
    weather_forecast forecast;

    // Generate a random weather condition
    int condition = rand() % 4;
    switch (condition) {
        case 0:
            forecast.condition = SUNNY;
            break;
        case 1:
            forecast.condition = CLOUDY;
            break;
        case 2:
            forecast.condition = RAINY;
            break;
        case 3:
            forecast.condition = STORMY;
            break;
    }

    // Generate a random temperature
    forecast.temperature = rand() % 30 + 10;

    // Generate a random humidity
    forecast.humidity = rand() % 100;

    // Generate a random wind speed
    forecast.wind_speed = rand() % 100;

    return forecast;
}

// Print the weather forecast
void print_weather_forecast(weather_forecast forecast) {
    switch (forecast.condition) {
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

    printf("The temperature is %d degrees Celsius.\n", forecast.temperature);
    printf("The humidity is %d percent.\n", forecast.humidity);
    printf("The wind speed is %d kilometers per hour.\n", forecast.wind_speed);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a weather forecast
    weather_forecast forecast = generate_weather_forecast();

    // Print the weather forecast
    print_weather_forecast(forecast);

    return 0;
}