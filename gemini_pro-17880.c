//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather data structure
typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
    int precipitation;
} weather_t;

// Initialize weather data
void init_weather(weather_t *weather) {
    // Set initial values
    weather->temperature = 20;
    weather->humidity = 50;
    weather->wind_speed = 10;
    weather->precipitation = 0;
}

// Update weather data
void update_weather(weather_t *weather) {
    // Randomly change weather data
    weather->temperature += rand() % 5 - 2;
    weather->humidity += rand() % 5 - 2;
    weather->wind_speed += rand() % 5 - 2;
    weather->precipitation = rand() % 2;
}

// Print weather data
void print_weather(weather_t *weather) {
    // Print weather data
    printf("Temperature: %d\n", weather->temperature);
    printf("Humidity: %d\n", weather->humidity);
    printf("Wind speed: %d\n", weather->wind_speed);
    printf("Precipitation: %d\n", weather->precipitation);
}

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize weather data
    weather_t weather;
    init_weather(&weather);

    // Update weather data 10 times
    for (int i = 0; i < 10; i++) {
        update_weather(&weather);
    }

    // Print weather data
    print_weather(&weather);

    return 0;
}