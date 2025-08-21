//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7

typedef struct Weather {
    int temperature; // in degrees Celsius
    int humidity; // in percentage
    int windSpeed; // in km/h
} Weather;

void generateWeather(Weather *weather) {
    weather->temperature = rand() % 41 - 10; // Generates temperature between -10°C to +30°C
    weather->humidity = rand() % 101; // Generates humidity between 0% to 100%
    weather->windSpeed = rand() % 101; // Generates wind speed between 0km/h to 100km/h
}

void printWeather(const Weather *weather, int day) {
    printf("Day %d: Temp: %2d°C | Humidity: %2d%% | Wind Speed: %2d km/h\n",
           day, weather->temperature, weather->humidity, weather->windSpeed);
}

void displayWeatherSummary(const Weather *weatherData) {
    printf("\nWeekly Weather Summary:\n");
    for (int i = 0; i < DAYS; i++) {
        printWeather(&weatherData[i], i + 1);
    }

    // Calculate averages
    int totalTemp = 0, totalHumidity = 0, totalWind = 0;
    for (int i = 0; i < DAYS; i++) {
        totalTemp += weatherData[i].temperature;
        totalHumidity += weatherData[i].humidity;
        totalWind += weatherData[i].windSpeed;
    }
    
    printf("\nAverage Temperature: %.2f°C\n", totalTemp / (float)DAYS);
    printf("Average Humidity: %.2f%%\n", totalHumidity / (float)DAYS);
    printf("Average Wind Speed: %.2f km/h\n", totalWind / (float)DAYS);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Weather weatherData[DAYS];

    for (int i = 0; i < DAYS; i++) {
        generateWeather(&weatherData[i]);
    }

    displayWeatherSummary(weatherData);

    return 0;
}