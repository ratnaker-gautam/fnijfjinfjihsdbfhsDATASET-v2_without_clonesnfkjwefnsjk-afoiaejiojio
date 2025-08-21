//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 10

typedef struct {
    int day;
    float temperature; // in Celsius
    float humidity;    // in percentage
    char condition[20]; // e.g., Sunny, Cloudy, Rainy
} Weather;

void generateWeather(Weather* w) {
    w->day = rand() % MAX_DAYS + 1; // Generate a day from 1 to MAX_DAYS

    // Randomly generate temperature, humidity, and condition
    w->temperature = (rand() % 401 - 100) / 10.0; // Range: -10.0 to +40.0
    w->humidity = rand() % 101; // Range: 0% to 100%

    int cond = rand() % 3;
    if (cond == 0)
        snprintf(w->condition, sizeof(w->condition), "Sunny");
    else if (cond == 1)
        snprintf(w->condition, sizeof(w->condition), "Cloudy");
    else
        snprintf(w->condition, sizeof(w->condition), "Rainy");
}

void printWeather(const Weather* w) {
    printf("Day %d:\n", w->day);
    printf("  Temperature: %.1f°C\n", w->temperature);
    printf("  Humidity: %.1f%%\n", w->humidity);
    printf("  Condition: %s\n", w->condition);
    printf("\n");
}

void analyzeWeather(const Weather* w, int count) {
    float totalTemp = 0.0;
    float totalHumidity = 0.0;
    int sunnyDays = 0;

    for (int i = 0; i < count; i++) {
        totalTemp += w[i].temperature;
        totalHumidity += w[i].humidity;

        if (strcmp(w[i].condition, "Sunny") == 0) {
            sunnyDays++;
        }
    }

    printf("Weather Analysis:\n");
    printf("  Average Temperature: %.1f°C\n", totalTemp / count);
    printf("  Average Humidity: %.1f%%\n", totalHumidity / count);
    printf("  Sunny Days: %d out of %d\n", sunnyDays, count);
}

int main() {
    srand(time(0)); // Seed the random number generator

    Weather weather[MAX_DAYS];

    printf("Sherlock Holmes Weather Simulation\n");
    printf("===================================\n");

    // Generate weather for the next MAX_DAYS
    for (int i = 0; i < MAX_DAYS; i++) {
        generateWeather(&weather[i]);
    }

    // Print the generated weather
    for (int i = 0; i < MAX_DAYS; i++) {
        printWeather(&weather[i]);
    }

    // Analyze the generated weather
    analyzeWeather(weather, MAX_DAYS);

    return 0;
}