//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAX_DAYS 365
#define MIN_TEMP -20
#define MAX_TEMP 40
#define CHANCE_OF_RAIN 30

// Data structures
typedef struct {
    int day;
    int temp;
    int rain;
} WeatherData;

// Function prototypes
WeatherData generateWeatherData(void);
void printWeatherData(WeatherData data);

// Main function
int main(void) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate weather data for a year
    WeatherData weatherData[MAX_DAYS];
    for (int i = 0; i < MAX_DAYS; i++) {
        weatherData[i] = generateWeatherData();
    }

    // Print the weather data
    for (int i = 0; i < MAX_DAYS; i++) {
        printWeatherData(weatherData[i]);
    }

    return 0;
}

// Function to generate weather data for a single day
WeatherData generateWeatherData(void) {
    WeatherData data;

    // Generate the day
    data.day = rand() % MAX_DAYS + 1;

    // Generate the temperature
    data.temp = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;

    // Generate the rain
    data.rain = (rand() % 100) < CHANCE_OF_RAIN;

    return data;
}

// Function to print weather data for a single day
void printWeatherData(WeatherData data) {
    printf("Day: %d\n", data.day);
    printf("Temperature: %d\n", data.temp);
    printf("Rain: %s\n", data.rain ? "Yes" : "No");
    printf("\n");
}