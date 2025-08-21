//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define MIN_TEMP -20
#define MAX_TEMP 40
#define MIN_HUMIDITY 10
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 50
#define MIN_CLOUDINESS 0
#define MAX_CLOUDINESS 100

// Define structures
typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int cloudiness;
} WeatherData;

// Function prototypes
void generateWeatherData(WeatherData *weatherData);
void printWeatherReport(WeatherData weatherData);

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    WeatherData weatherData;

    // Generate random weather data
    generateWeatherData(&weatherData);

    // Print the weather report
    printWeatherReport(weatherData);

    return 0;
}

// Generate random weather data
void generateWeatherData(WeatherData *weatherData) {
    weatherData->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weatherData->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    weatherData->windSpeed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    weatherData->cloudiness = rand() % (MAX_CLOUDINESS - MIN_CLOUDINESS + 1) + MIN_CLOUDINESS;
}

// Print the weather report
void printWeatherReport(WeatherData weatherData) {
    printf("The current weather conditions are:\n");
    printf("Temperature: %d degrees Celsius\n", weatherData.temperature);
    printf("Humidity: %d%%\n", weatherData.humidity);
    printf("Wind Speed: %d km/h\n", weatherData.windSpeed);
    printf("Cloudiness: %d%%\n", weatherData.cloudiness);
}