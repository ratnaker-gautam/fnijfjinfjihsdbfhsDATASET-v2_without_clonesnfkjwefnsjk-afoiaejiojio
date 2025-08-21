//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7 // Number of days to simulate
#define HOURS_IN_DAY 24

typedef struct {
    int temperature; // Temperature in °C
    int humidity;    // Humidity in percentage
    char *condition; // Weather condition
} Weather;

const char *conditions[] = {"Sunny", "Cloudy", "Rainy", "Stormy", "Windy"};

Weather generateWeather(int hour) {
    Weather w;
    
    // Base temperature and humidity values depending on the hour
    if (hour < 6) { // Nighttime
        w.temperature = rand() % (15 - 10 + 1) + 10; // 10°C - 15°C
        w.humidity = rand() % (100 - 80 + 1) + 80; // 80% - 100%
        w.condition = conditions[1]; // Cloudy
    } else if (hour < 12) { // Morning
        w.temperature = rand() % (20 - 15 + 1) + 15; // 15°C - 20°C
        w.humidity = rand() % (80 - 60 + 1) + 60; // 60% - 80%
        w.condition = conditions[rand() % 2]; // Sunny or Cloudy
    } else if (hour < 18) { // Afternoon
        w.temperature = rand() % (30 - 20 + 1) + 20; // 20°C - 30°C
        w.humidity = rand() % (60 - 40 + 1) + 40; // 40% - 60%
        w.condition = conditions[rand() % 3]; // Sunny, Cloudy, or Rainy
    } else { // Evening
        w.temperature = rand() % (20 - 15 + 1) + 15; // 15°C - 20°C
        w.humidity = rand() % (70 - 50 + 1) + 50; // 50% - 70%
        w.condition = conditions[rand() % 2]; // Cloudy or Windy
    }

    // 10% chance of stormy weather in the evening
    if (hour >= 18 && rand() % 10 == 0) {
        w.condition = conditions[3]; // Stormy
    }

    return w;
}

void printWeather(int day) {
    printf("Day %d Weather Simulation:\n", day + 1);
    for (int hour = 0; hour < HOURS_IN_DAY; hour++) {
        Weather w = generateWeather(hour);
        printf("Hour %02d: Temperature: %d°C, Humidity: %d%%, Condition: %s\n", 
                hour, w.temperature, w.humidity, w.condition);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    for (int day = 0; day < NUM_DAYS; day++) {
        printWeather(day);
    }

    return 0;
}