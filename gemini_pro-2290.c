//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <assert.h>

// Weather data structure
typedef struct weather {
    float temperature;
    float humidity;
    float wind_speed;
    float wind_direction;
    float pressure;
    char description[100];
} weather_t;

// Function to generate a random weather forecast
weather_t generate_forecast() {
    weather_t forecast;
    srand(time(NULL));
    
    // Temperature
    forecast.temperature = (float)rand() / (float)RAND_MAX * (25.0 - 10.0) + 10.0;
    
    // Humidity
    forecast.humidity = (float)rand() / (float)RAND_MAX * (100.0 - 0.0) + 0.0;
    
    // Wind speed
    forecast.wind_speed = (float)rand() / (float)RAND_MAX * (20.0 - 0.0) + 0.0;
    
    // Wind direction
    forecast.wind_direction = (float)rand() / (float)RAND_MAX * (360.0 - 0.0) + 0.0;
    
    // Pressure
    forecast.pressure = (float)rand() / (float)RAND_MAX * (1000.0 - 900.0) + 900.0;
    
    // Description
    char descriptions[][100] = {"Sunny", "Partly Cloudy", "Mostly Cloudy", "Overcast", "Rain", "Snow"};
    int index = rand() % 6;
    strcpy(forecast.description, descriptions[index]);
    
    return forecast;
}

// Function to print the weather forecast
void print_forecast(weather_t forecast) {
    printf("Temperature: %.1f degrees Celsius\n", forecast.temperature);
    printf("Humidity: %.1f%%\n", forecast.humidity);
    printf("Wind speed: %.1f km/h\n", forecast.wind_speed);
    printf("Wind direction: %.1f degrees\n", forecast.wind_direction);
    printf("Pressure: %.1f hPa\n", forecast.pressure);
    printf("Description: %s\n", forecast.description);
}

// Main function
int main() {
    // Generate a random weather forecast
    weather_t forecast = generate_forecast();
    
    // Print the weather forecast
    print_forecast(forecast);
    
    return 0;
}