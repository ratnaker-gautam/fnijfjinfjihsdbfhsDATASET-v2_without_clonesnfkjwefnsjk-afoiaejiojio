//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7
#define NUM_HOURS_PER_DAY 24
#define NUM_MINUTES_PER_HOUR 60
#define NUM_SECONDS_PER_MINUTE 60

// Data structure for storing weather information
typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
} WeatherData;

// Function to generate random weather data
WeatherData generateRandomWeatherData(int maxTemperature, int minTemperature, int maxHumidity, int minHumidity, int maxWindSpeed, int minWindSpeed) {
    WeatherData weatherData;
    weatherData.temperature = rand() % (maxTemperature - minTemperature + 1) + minTemperature;
    weatherData.humidity = rand() % (maxHumidity - minHumidity + 1) + minHumidity;
    weatherData.windSpeed = rand() % (maxWindSpeed - minWindSpeed + 1) + minWindSpeed;
    return weatherData;
}

// Function to print weather data
void printWeatherData(WeatherData weatherData) {
    printf("Temperature: %d\n", weatherData.temperature);
    printf("Humidity: %d\n", weatherData.humidity);
    printf("Wind Speed: %d\n", weatherData.windSpeed);
}

// Function to print weather forecast for the next few days
void printWeatherForecast(WeatherData* weatherDataArray, int numDays) {
    for (int i = 0; i < numDays; i++) {
        printf("Day %d Forecast:\n", i + 1);
        printWeatherData(weatherDataArray[i]);
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Generate weather data for the next few days
    WeatherData weatherDataArray[NUM_DAYS];
    for (int i = 0; i < NUM_DAYS; i++) {
        weatherDataArray[i] = generateRandomWeatherData(30, 20, 80, 50, 20, 5);
    }

    // Print weather forecast for the next few days
    printWeatherForecast(weatherDataArray, NUM_DAYS);

    return 0;
}