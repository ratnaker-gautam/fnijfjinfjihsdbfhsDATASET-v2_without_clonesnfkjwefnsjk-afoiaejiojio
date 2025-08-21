//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The weather data structure
typedef struct {
    float temperature;
    float humidity;
    float wind_speed;
    float wind_direction;
    float pressure;
} weather_t;

// The weather simulation function
void weather_simulation(weather_t *weather) {
    // Update the temperature
    weather->temperature += (rand() % 10) * 0.1f;

    // Update the humidity
    weather->humidity += (rand() % 10) * 0.1f;

    // Update the wind speed
    weather->wind_speed += (rand() % 10) * 0.1f;

    // Update the wind direction
    weather->wind_direction += (rand() % 10) * 0.1f;

    // Update the pressure
    weather->pressure += (rand() % 10) * 0.1f;
}

// The main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the weather data structure
    weather_t weather;

    // Initialize the weather data
    weather.temperature = 20.0f;
    weather.humidity = 50.0f;
    weather.wind_speed = 10.0f;
    weather.wind_direction = 0.0f;
    weather.pressure = 1000.0f;

    // Run the weather simulation
    for (int i = 0; i < 1000; i++) {
        weather_simulation(&weather);

        // Print the weather data
        printf("Temperature: %.1f degrees Celsius\n", weather.temperature);
        printf("Humidity: %.1f%%\n", weather.humidity);
        printf("Wind speed: %.1f m/s\n", weather.wind_speed);
        printf("Wind direction: %.1f degrees\n", weather.wind_direction);
        printf("Pressure: %.1f hPa\n", weather.pressure);

        printf("\n");
    }

    return 0;
}