//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Weather variables
#define MAX_TEMP 100
#define MIN_TEMP 0
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 50
#define MIN_WIND_SPEED 0
#define MAX_RAINFALL 100
#define MIN_RAINFALL 0
#define MAX_CLOUDINESS 100
#define MIN_CLOUDINESS 0

// Weather data structure
typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int rainfall;
    int cloudiness;
} Weather;

// Generate random weather data
Weather generateRandomWeather() {
    Weather weather;
    weather.temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather.humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    weather.windSpeed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    weather.rainfall = rand() % (MAX_RAINFALL - MIN_RAINFALL + 1) + MIN_RAINFALL;
    weather.cloudiness = rand() % (MAX_CLOUDINESS - MIN_CLOUDINESS + 1) + MIN_CLOUDINESS;
    return weather;
}

// Print weather data
void printWeather(Weather weather) {
    printf("Temperature: %d\n", weather.temperature);
    printf("Humidity: %d\n", weather.humidity);
    printf("Wind Speed: %d\n", weather.windSpeed);
    printf("Rainfall: %d\n", weather.rainfall);
    printf("Cloudiness: %d\n", weather.cloudiness);
}

// Main function
int main() {
    srand(time(NULL));
    int numDays = rand() % 31 + 1; // Generate random number of days between 1 and 31
    Weather weather;
    for (int i = 0; i < numDays; i++) {
        // Generate random weather data for each day
        weather = generateRandomWeather();
        // Print weather data for each day
        printf("Day %d:\n", i+1);
        printWeather(weather);
        printf("\n");
    }
    return 0;
}