//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MIN_TEMP 0
#define MAX_TEMP 100
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND 0
#define MAX_WIND 100
#define MIN_RAIN 0
#define MAX_RAIN 100

// Data structure for weather data
typedef struct {
    int day;
    int temperature;
    int humidity;
    int wind;
    int rain;
} WeatherData;

// Function prototypes
void generateWeatherData(WeatherData *weatherData);
void printWeatherData(WeatherData *weatherData);

int main() {
    WeatherData weatherData;

    // Generate weather data for a year
    for (int i = 0; i < MAX_DAYS; i++) {
        generateWeatherData(&weatherData);
        printf("Day %d:\n", i + 1);
        printWeatherData(&weatherData);
        printf("\n");
    }

    return 0;
}

// Generate random weather data
void generateWeatherData(WeatherData *weatherData) {
    srand(time(NULL));

    // Temperature
    weatherData->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

    // Humidity
    weatherData->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;

    // Wind
    weatherData->wind = rand() % (MAX_WIND - MIN_WIND + 1) + MIN_WIND;

    // Rain
    weatherData->rain = rand() % (MAX_RAIN - MIN_RAIN + 1) + MIN_RAIN;

    // Day
    weatherData->day = rand() % MAX_DAYS;
}

// Print weather data
void printWeatherData(WeatherData *weatherData) {
    printf("Temperature: %d\n", weatherData->temperature);
    printf("Humidity: %d\n", weatherData->humidity);
    printf("Wind: %d\n", weatherData->wind);
    printf("Rain: %d\n", weatherData->rain);
}