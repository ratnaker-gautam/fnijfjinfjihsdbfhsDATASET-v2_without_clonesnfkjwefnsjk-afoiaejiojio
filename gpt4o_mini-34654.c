//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_MONTH 30
#define HOURS_IN_DAY 24

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY,
    SNOWY
} WeatherType;

typedef struct {
    WeatherType weather[DAYS_IN_MONTH][HOURS_IN_DAY];
} WeatherSimulation;

void initializeWeather(WeatherSimulation *sim) {
    for (int day = 0; day < DAYS_IN_MONTH; day++) {
        for (int hour = 0; hour < HOURS_IN_DAY; hour++) {
            sim->weather[day][hour] = rand() % 5; // Random weather for each hour
        }
    }
}

const char* weatherToString(WeatherType weather) {
    switch(weather) {
        case SUNNY: return "Sunny";
        case CLOUDY: return "Cloudy";
        case RAINY: return "Rainy";
        case STORMY: return "Stormy";
        case SNOWY: return "Snowy";
        default: return "Unknown";
    }
}

void printDailyWeather(WeatherSimulation *sim, int day) {
    printf("Weather report for day %d:\n", day + 1);
    for (int hour = 0; hour < HOURS_IN_DAY; hour++) {
        printf("Hour %02d: %s\n", hour, weatherToString(sim->weather[day][hour]));
    }
    printf("\n");
}

void printMonthlyWeather(WeatherSimulation *sim) {
    for (int day = 0; day < DAYS_IN_MONTH; day++) {
        printDailyWeather(sim, day);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    WeatherSimulation simulation;

    initializeWeather(&simulation);
    
    printf("Monthly Weather Simulation\n");
    printf("===========================\n");
    printMonthlyWeather(&simulation);

    printf("Weather analysis complete.\n");
    return 0;
}