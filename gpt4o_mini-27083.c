//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7

// Weather condition enumeration
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY,
    SNOWY
} WeatherCondition;

// Weather structure to hold daily weather data
typedef struct {
    WeatherCondition condition;
    float temperature; // Degrees Celsius
    float humidity;    // Percentage
    float wind_speed;  // km/h
} Weather;

// Function to get a random WeatherCondition
WeatherCondition get_random_weather_condition() {
    return rand() % 5; // Random int from 0 to 4
}

// Function to generate a random temperature
float get_random_temperature(WeatherCondition condition) {
    switch (condition) {
        case SUNNY: return (float)(rand() % 10 + 20);  // 20-29 degrees
        case CLOUDY: return (float)(rand() % 10 + 15); // 15-24 degrees
        case RAINY: return (float)(rand() % 5 + 10);    // 10-14 degrees
        case STORMY: return (float)(rand() % 5 + 5);     // 5-9 degrees
        case SNOWY: return (float)(rand() % 5 - 5);     // -5-0 degrees
        default: return 0.0;
    }
}

// Function to generate random humidity
float get_random_humidity(WeatherCondition condition) {
    switch (condition) {
        case SUNNY: return (float)(rand() % 30 + 40);    // 40-70%
        case CLOUDY: return (float)(rand() % 20 + 50);   // 50-70%
        case RAINY: return (float)(rand() % 20 + 60);     // 60-80%
        case STORMY: return (float)(rand() % 20 + 70);    // 70-90%
        case SNOWY: return (float)(rand() % 30 + 80);      // 80-100%
        default: return 0.0;
    }
}

// Function to generate random wind speed
float get_random_wind_speed(WeatherCondition condition) {
    return (float)(rand() % 30); // Random wind speed 0-29 km/h
}

// Function to print weather details
void print_weather_forecast(Weather weather, int day) {
    const char *weather_conditions[] = {"Sunny", "Cloudy", "Rainy", "Stormy", "Snowy"};
    printf("Day %d:\n", day + 1);
    printf("Weather: %s\n", weather_conditions[weather.condition]);
    printf("Temperature: %.1f°C\n", weather.temperature);
    printf("Humidity: %.1f%%\n", weather.humidity);
    printf("Wind Speed: %.1f km/h\n\n", weather.wind_speed);
}

int main() {
    srand(time(0)); // Seed the random number generator

    Weather week_weather[DAYS_IN_WEEK];

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        week_weather[i].condition = get_random_weather_condition();
        week_weather[i].temperature = get_random_temperature(week_weather[i].condition);
        week_weather[i].humidity = get_random_humidity(week_weather[i].condition);
        week_weather[i].wind_speed = get_random_wind_speed(week_weather[i].condition);
    }

    printf("Weekly Weather Forecast:\n");
    printf("=========================\n");

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        print_weather_forecast(week_weather[i], i);
    }

    return 0;
}