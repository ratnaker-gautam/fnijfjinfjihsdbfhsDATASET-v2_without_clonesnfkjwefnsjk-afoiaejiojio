//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define NUM_WEATHER_TYPES 6

// Structure to hold weather data
typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int precipitation;
    char weatherType[20];
} Weather;

// Function to generate a random weather type
char* generateWeatherType() {
    char* weatherTypes[] = {"Sunny", "Cloudy", "Rainy", "Stormy", "Snowy", "Foggy"};
    return weatherTypes[rand() % NUM_WEATHER_TYPES];
}

// Function to generate a random weather condition
void generateWeather(Weather* weather) {
    weather->temperature = rand() % 101 - 50;
    weather->humidity = rand() % 101;
    weather->windSpeed = rand() % 51 + 1;
    weather->precipitation = rand() % 101;
    weather->weatherType[0] = '\0';
    strcat(weather->weatherType, generateWeatherType());
}

// Function to print weather data
void printWeather(Weather* weather) {
    printf("Temperature: %d\n", weather->temperature);
    printf("Humidity: %d\n", weather->humidity);
    printf("Wind Speed: %d\n", weather->windSpeed);
    printf("Precipitation: %d\n", weather->precipitation);
    printf("Weather Type: %s\n", weather->weatherType);
}

// Function to simulate weather for a given city
void simulateWeather(int city) {
    int i;
    Weather weather;

    // Initialize weather data
    for (i = 0; i < NUM_WEATHER_TYPES; i++) {
        weather.temperature = rand() % 101 - 50;
        weather.humidity = rand() % 101;
        weather.windSpeed = rand() % 51 + 1;
        weather.precipitation = rand() % 101;
        weather.weatherType[0] = '\0';
        strcat(weather.weatherType, generateWeatherType());
    }

    // Print weather data
    printf("Weather data for city %d:\n", city);
    printWeather(&weather);
}

int main() {
    int i;

    // Seed random number generator
    srand(time(NULL));

    // Simulate weather for each city
    for (i = 0; i < NUM_CITIES; i++) {
        printf("Weather data for city %d:\n", i + 1);
        simulateWeather(i);
    }

    return 0;
}