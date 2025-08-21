//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7

typedef struct {
    int day;
    int temperature; // Celsius
    int humidity;    // percentage
    char condition[20]; // Weather conditions e.g. sunny, rainy
} Weather;

void generateWeather(Weather *w, int day) {
    w->day = day;

    // Random temperature between -10 and 35
    w->temperature = rand() % 46 - 10;

    // Random humidity between 20 and 100
    w->humidity = rand() % 81 + 20;

    // Random weather conditions
    const char *conditions[] = {"Sunny", "Rainy", "Cloudy", "Windy", "Snowy", "Stormy"};
    strcpy(w->condition, conditions[rand() % 6]);
}

void printWeatherReport(Weather *w) {
    printf("Day %d\n", w->day);
    printf("Temperature: %d°C\n", w->temperature);
    printf("Humidity: %d%%\n", w->humidity);
    printf("Condition: %s\n", w->condition);
    printf("------------------------\n");
}

void analyzeWeather(Weather *weeklyWeather) {
    int totalTemperature = 0;
    int totalHumidity = 0;
    int sunnyDays = 0;

    for (int i = 0; i < NUM_DAYS; i++) {
        totalTemperature += weeklyWeather[i].temperature;
        totalHumidity += weeklyWeather[i].humidity;
        if (strcmp(weeklyWeather[i].condition, "Sunny") == 0) {
            sunnyDays++;
        }
    }

    printf("Average Temperature: %.2f°C\n", totalTemperature / (float)NUM_DAYS);
    printf("Average Humidity: %.2f%%\n", totalHumidity / (float)NUM_DAYS);
    printf("Total Sunny Days: %d out of %d\n", sunnyDays, NUM_DAYS);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Weather weeklyWeather[NUM_DAYS];

    printf("Weather Simulation Report\n");
    printf("===========================\n");

    for (int i = 0; i < NUM_DAYS; i++) {
        generateWeather(&weeklyWeather[i], i + 1);
        printWeatherReport(&weeklyWeather[i]);
    }

    printf("===========================\n");
    analyzeWeather(weeklyWeather);

    return 0;
}