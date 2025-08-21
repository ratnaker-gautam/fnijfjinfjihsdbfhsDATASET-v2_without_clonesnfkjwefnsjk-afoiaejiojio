//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Linus Torvalds
// Linus-style weather simulation

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the constants
#define MAX_TEMP 40
#define MIN_TEMP 0
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 100
#define MIN_WIND_SPEED 0

// Define the data structures
typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
} WeatherData;

// Define the functions
void generate_weather_data(WeatherData *weather_data);
void print_weather_report(WeatherData weather_data);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the weather data
    WeatherData weather_data;
    generate_weather_data(&weather_data);

    // Print the weather report
    print_weather_report(weather_data);

    return 0;
}

// Generate the weather data
void generate_weather_data(WeatherData *weather_data) {
    // Generate the temperature
    weather_data->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

    // Generate the humidity
    weather_data->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;

    // Generate the wind speed
    weather_data->wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
}

// Print the weather report
void print_weather_report(WeatherData weather_data) {
    printf("Weather Report\n");
    printf("Temperature: %d degrees Celsius\n", weather_data.temperature);
    printf("Humidity: %d%%\n", weather_data.humidity);
    printf("Wind speed: %d km/h\n", weather_data.wind_speed);
}