//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Temperature range in Celsius
#define MIN_TEMP -20
#define MAX_TEMP 40

// Humidity range in percentage
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Wind speed range in kilometers per hour
#define MIN_WIND 0
#define MAX_WIND 100

// Cloud cover range in percentage
#define MIN_CLOUD 0
#define MAX_CLOUD 100

// Precipitation range in millimeters per hour
#define MIN_PRECIP 0
#define MAX_PRECIP 10

// Define the weather struct
typedef struct weather {
    float temperature;
    float humidity;
    float wind_speed;
    float cloud_cover;
    float precipitation;
} weather_t;

// Generate a random weather condition
weather_t generate_weather() {
    weather_t weather;

    // Generate random temperature
    weather.temperature = (float)(rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;

    // Generate random humidity
    weather.humidity = (float)(rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;

    // Generate random wind speed
    weather.wind_speed = (float)(rand() % (MAX_WIND - MIN_WIND + 1)) + MIN_WIND;

    // Generate random cloud cover
    weather.cloud_cover = (float)(rand() % (MAX_CLOUD - MIN_CLOUD + 1)) + MIN_CLOUD;

    // Generate random precipitation
    weather.precipitation = (float)(rand() % (MAX_PRECIP - MIN_PRECIP + 1)) + MIN_PRECIP;

    return weather;
}

// Print the weather condition
void print_weather(weather_t weather) {
    printf("Temperature: %.1f degrees Celsius\n", weather.temperature);
    printf("Humidity: %.1f percent\n", weather.humidity);
    printf("Wind speed: %.1f kilometers per hour\n", weather.wind_speed);
    printf("Cloud cover: %.1f percent\n", weather.cloud_cover);
    printf("Precipitation: %.1f millimeters per hour\n", weather.precipitation);
}

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate a random weather condition
    weather_t weather = generate_weather();

    // Print the weather condition
    print_weather(weather);

    return 0;
}