//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30

typedef struct {
    int day;
    float temperature; // in Celsius
    float humidity;    // in percentage
    float windSpeed;   // in km/h
    char condition[20]; // sunny, cloudy, rainy, stormy
} Weather;

const char *conditions[] = {"Sunny", "Cloudy", "Rainy", "Stormy"};

void generateWeather(Weather *weather) {
    for (int i = 0; i < DAYS; i++) {
        weather[i].day = i + 1;
        weather[i].temperature = ((rand() % 301) / 10.0) - 10.0; // Generate temperatures between -10.0 and 30.0
        weather[i].humidity = rand() % 101; // Humidity between 0 and 100
        weather[i].windSpeed = (rand() % 101); // Wind speed between 0 and 100 km/h
        int condIndex = rand() % 4; // Randomly select a weather condition
        snprintf(weather[i].condition, sizeof(weather[i].condition), "%s", conditions[condIndex]);
    }
}

void printWeather(const Weather *weather) {
    printf("Weather Simulation for 30 Days:\n");
    printf("----------------------------------\n");
    printf("| Day | Temperature | Humidity | Wind Speed | Condition |\n");
    printf("----------------------------------\n");

    for (int i = 0; i < DAYS; i++) {
        printf("| %3d |    %5.1f    |   %3.0f%%  |    %6.1f   |   %-10s |\n",
               weather[i].day,
               weather[i].temperature,
               weather[i].humidity,
               weather[i].windSpeed,
               weather[i].condition);
    }
    printf("----------------------------------\n");
}

void simulateWeather() {
    Weather weather[DAYS];
    srand(time(NULL));

    generateWeather(weather);
    printWeather(weather);
}

int main() {
    simulateWeather();
    return 0;
}