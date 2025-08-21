//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

// Define struct for weather conditions
typedef struct {
    char* description;
    int temperature;
    int humidity;
    int windSpeed;
} WeatherConditions;

// Function prototypes
void generateRandomWeather(WeatherConditions* weather);
void printWeather(WeatherConditions* weather);

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Define weather conditions for each day of the week
    WeatherConditions weather[DAYS_IN_WEEK];

    // Generate random weather for each day
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        generateRandomWeather(&weather[i]);
    }

    // Print weather forecast for the week
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        printf("Day %d:\n", i + 1);
        printWeather(&weather[i]);
        printf("\n");
    }

    return 0;
}

void generateRandomWeather(WeatherConditions* weather) {
    // Define possible weather conditions
    const char* descriptions[] = {"Sunny", "Rainy", "Cloudy", "Stormy"};
    const int temperatures[] = {25, 15, 20, 10};
    const int humidity[] = {40, 80, 60, 90};
    const int windSpeeds[] = {5, 10, 20, 30};

    // Randomly select weather condition
    int index = rand() % 4;
    weather->description = descriptions[index];
    weather->temperature = temperatures[index];
    weather->humidity = humidity[index];
    weather->windSpeed = windSpeeds[index];
}

void printWeather(WeatherConditions* weather) {
    printf("Description: %s\n", weather->description);
    printf("Temperature: %d degrees Celsius\n", weather->temperature);
    printf("Humidity: %d%%\n", weather->humidity);
    printf("Wind Speed: %d km/h\n", weather->windSpeed);
}