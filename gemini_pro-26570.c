//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAP_SIZE 100
#define RAIN_CHANCE 0.3
#define STORM_CHANCE 0.1
#define WIND_CHANCE 0.2
#define MAX_WIND_SPEED 10

typedef struct {
    double temperature;
    double humidity;
    double wind_speed;
    double wind_direction;
    int is_raining;
    int is_storming;
} Weather;

void generate_weather(Weather *weather) {
    // Generate random temperature between -20 and 40 degrees Celsius
    weather->temperature = -20 + (rand() % 61);

    // Generate random humidity between 0 and 100%
    weather->humidity = (rand() % 101);

    // Generate random wind speed between 0 and 10 m/s
    weather->wind_speed = (rand() % 11);

    // Generate random wind direction between 0 and 360 degrees
    weather->wind_direction = (rand() % 361);

    // Generate random boolean for rain
    weather->is_raining = (rand() % 101) < (RAIN_CHANCE * 100);

    // Generate random boolean for storm
    weather->is_storming = (rand() % 101) < (STORM_CHANCE * 100);
}

void print_weather(Weather weather) {
    printf("Temperature: %.1f degrees Celsius\n", weather.temperature);
    printf("Humidity: %.1f%%\n", weather.humidity);
    printf("Wind speed: %.1f m/s\n", weather.wind_speed);
    printf("Wind direction: %.1f degrees\n", weather.wind_direction);
    printf("Is raining: %s\n", weather.is_raining ? "Yes" : "No");
    printf("Is storming: %s\n", weather.is_storming ? "Yes" : "No");
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create weather struct
    Weather weather;

    // Generate random weather data
    generate_weather(&weather);

    // Print weather data
    print_weather(weather);

    return 0;
}