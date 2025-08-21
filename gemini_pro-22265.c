//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the temperature ranges
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the humidity ranges
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed ranges
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Generate a random number between min and max
int random_range(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Generate a random weather type
int random_weather_type() {
    return random_range(SUNNY, SNOWY);
}

// Generate a random temperature
int random_temperature() {
    return random_range(MIN_TEMP, MAX_TEMP);
}

// Generate a random humidity
int random_humidity() {
    return random_range(MIN_HUMIDITY, MAX_HUMIDITY);
}

// Generate a random wind speed
int random_wind_speed() {
    return random_range(MIN_WIND_SPEED, MAX_WIND_SPEED);
}

// Print the weather forecast
void print_weather_forecast(int weather_type, int temperature, int humidity, int wind_speed) {
    char *weather_type_str;
    switch (weather_type) {
        case SUNNY:
            weather_type_str = "Sunny";
            break;
        case CLOUDY:
            weather_type_str = "Cloudy";
            break;
        case RAINY:
            weather_type_str = "Rainy";
            break;
        case SNOWY:
            weather_type_str = "Snowy";
            break;
    }

    printf("The weather forecast for today is: %s, %d degrees Celsius, %d%% humidity, %d km/h wind speed.\n", weather_type_str, temperature, humidity, wind_speed);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random weather forecast
    int weather_type = random_weather_type();
    int temperature = random_temperature();
    int humidity = random_humidity();
    int wind_speed = random_wind_speed();

    // Print the weather forecast
    print_weather_forecast(weather_type, temperature, humidity, wind_speed);

    return 0;
}