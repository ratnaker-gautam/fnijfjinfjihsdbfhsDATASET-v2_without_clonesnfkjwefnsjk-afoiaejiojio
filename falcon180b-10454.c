//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of days to simulate
#define DAYS_TO_SIMULATE 7

// Define the number of hours in a day
#define HOURS_PER_DAY 24

// Define the maximum temperature range
#define MAX_TEMP_RANGE 20

// Define the minimum temperature range
#define MIN_TEMP_RANGE 10

// Define the temperature step size
#define TEMP_STEP_SIZE 1

// Define the weather condition enum
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
} WeatherCondition;

// Define the weather data struct
typedef struct {
    int temperature;
    WeatherCondition condition;
} WeatherData;

// Function to generate random weather data
WeatherData generateRandomWeatherData() {
    WeatherData weatherData;
    weatherData.temperature = rand() % (MAX_TEMP_RANGE - MIN_TEMP_RANGE + 1) + MIN_TEMP_RANGE;
    weatherData.condition = (WeatherCondition) rand() % 4;
    return weatherData;
}

// Function to print the weather data
void printWeatherData(WeatherData weatherData) {
    printf("Temperature: %d\n", weatherData.temperature);
    switch (weatherData.condition) {
        case SUNNY:
            printf("Condition: Sunny\n");
            break;
        case CLOUDY:
            printf("Condition: Cloudy\n");
            break;
        case RAINY:
            printf("Condition: Rainy\n");
            break;
        case SNOWY:
            printf("Condition: Snowy\n");
            break;
    }
}

// Function to simulate weather for a given number of days
void simulateWeather(int days) {
    srand(time(NULL));
    for (int i = 0; i < days; i++) {
        WeatherData weatherData = generateRandomWeatherData();
        printWeatherData(weatherData);
        printf("\n");
    }
}

int main() {
    simulateWeather(DAYS_TO_SIMULATE);
    return 0;
}