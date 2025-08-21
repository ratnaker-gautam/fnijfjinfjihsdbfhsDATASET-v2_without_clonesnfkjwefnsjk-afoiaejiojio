//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7

// Enum to represent different weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    WINDY,
    STORMY
} WeatherCondition;

// Struct to hold weather data
typedef struct {
    int day;
    int temperature;  // Temperature in Celsius
    int humidity;     // Humidity in percentage
    int windSpeed;    // Wind speed in km/h
    WeatherCondition condition;
} Weather;

// Function to generate random weather condition
WeatherCondition generateWeatherCondition() {
    return rand() % 6; // Random number between 0 and 5
}

// Function to generate random weather data for a day
Weather generateWeather(int day) {
    Weather weather;
    weather.day = day;
    weather.temperature = rand() % 35; // Temperature between 0 and 34
    weather.humidity = rand() % 101;   // Humidity between 0 and 100.
    weather.windSpeed = rand() % 50;    // Wind speed between 0 and 49
    weather.condition = generateWeatherCondition();
    return weather;
}

// Function to convert weather condition enum to string
const char* conditionToString(WeatherCondition condition) {
    switch (condition) {
        case SUNNY: return "Sunny";
        case CLOUDY: return "Cloudy";
        case RAINY: return "Rainy";
        case SNOWY: return "Snowy";
        case WINDY: return "Windy";
        case STORMY: return "Stormy";
        default: return "Unknown";
    }
}

// Function to display weather for one day
void displayWeather(const Weather* weather) {
    printf("Day %d: ", weather->day);
    printf("Temperature: %d°C, Humidity: %d%%, Wind Speed: %d km/h, Condition: %s\n",
           weather->temperature, weather->humidity, weather->windSpeed,
           conditionToString(weather->condition));
}

// Function to generate and display weekly weather
void runWeatherSimulation() {
    Weather weekWeather[DAYS_IN_WEEK];
    srand(time(NULL)); // Seed random number generator

    // Generate and display weather for each day
    for (int day = 0; day < DAYS_IN_WEEK; day++) {
        weekWeather[day] = generateWeather(day + 1);
    }

    // Display the week's weather
    printf("Weather forecast for the week:\n");
    for (int day = 0; day < DAYS_IN_WEEK; day++) {
        displayWeather(&weekWeather[day]);
    }
}

int main() {
    printf("Welcome to the Weather Simulation Program!\n\n");
    runWeatherSimulation();
    return 0;
}