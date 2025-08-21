//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int day;
    float temperature;
    float humidity;
    char weatherDescription[20];
} Weather;

void generateRandomWeather(Weather *weather) {
    weather->temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
    weather->humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;
    if (weather->humidity < 30) {
        snprintf(weather->weatherDescription, sizeof(weather->weatherDescription), "Sunny");
    } else if (weather->humidity < 60) {
        snprintf(weather->weatherDescription, sizeof(weather->weatherDescription), "Partly Cloudy");
    } else {
        snprintf(weather->weatherDescription, sizeof(weather->weatherDescription), "Rainy");
    }
}

void displayWeather(const Weather *weather) {
    printf("Day %d: Temperature: %.1f°C, Humidity: %.1f%%, Weather: %s\n",
           weather->day, weather->temperature, weather->humidity, weather->weatherDescription);
}

void simulateWeather(Weather *weatherData) {
    for (int day = 0; day < DAYS; day++) {
        weatherData[day].day = day + 1;
        generateRandomWeather(&weatherData[day]);
    }
}

void displaySummary(const Weather *weatherData) {
    float totalTemperature = 0, totalHumidity = 0;
    int sunnyDays = 0, rainyDays = 0, partlyCloudyDays = 0;

    for (int day = 0; day < DAYS; day++) {
        totalTemperature += weatherData[day].temperature;
        totalHumidity += weatherData[day].humidity;

        if (strcmp(weatherData[day].weatherDescription, "Sunny") == 0) {
            sunnyDays++;
        } else if (strcmp(weatherData[day].weatherDescription, "Rainy") == 0) {
            rainyDays++;
        } else {
            partlyCloudyDays++;
        }
    }

    printf("\nWeather Summary:\n");
    printf("Average Temperature: %.1f°C\n", totalTemperature / DAYS);
    printf("Average Humidity: %.1f%%\n", totalHumidity / DAYS);
    printf("Sunny Days: %d\n", sunnyDays);
    printf("Partly Cloudy Days: %d\n", partlyCloudyDays);
    printf("Rainy Days: %d\n", rainyDays);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Weather weatherData[DAYS];

    simulateWeather(weatherData);

    printf("30-Day Weather Forecast:\n");
    printf("-------------------------\n");
    for (int day = 0; day < DAYS; day++) {
        displayWeather(&weatherData[day]);
    }

    displaySummary(weatherData);

    return 0;
}