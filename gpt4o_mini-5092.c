//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    STORMY
} WeatherType;

typedef struct {
    WeatherType type;
    int temperature; // in Celsius
    int humidity; // in percentage
} DailyWeather;

void generateWeather(DailyWeather *weather) {
    // Randomly generate weather type
    weather->type = rand() % 5;

    // Generate temperature and humidity based on weather type
    switch (weather->type) {
        case SUNNY:
            weather->temperature = rand() % 16 + 15; // 15 to 30 degrees
            weather->humidity = rand() % 21 + 40; // 40 to 60 percent
            break;
        case CLOUDY:
            weather->temperature = rand() % 11 + 10; // 10 to 20 degrees
            weather->humidity = rand() % 21 + 50; // 50 to 70 percent
            break;
        case RAINY:
            weather->temperature = rand() % 11 + 5; // 5 to 15 degrees
            weather->humidity = rand() % 31 + 70; // 70 to 100 percent
            break;
        case SNOWY:
            weather->temperature = rand() % 5 - 5; // -5 to 0 degrees
            weather->humidity = rand() % 21 + 60; // 60 to 80 percent
            break;
        case STORMY:
            weather->temperature = rand() % 11 + 5; // 5 to 15 degrees
            weather->humidity = rand() % 21 + 80; // 80 to 100 percent
            break;
    }
}

void displayWeather(DailyWeather *weather, int day) {
    const char *weatherTypes[] = {"Sunny", "Cloudy", "Rainy", "Snowy", "Stormy"};
    
    printf("Day %2d: %s, Temp: %2d°C, Humidity: %3d%%\n",
           day + 1,
           weatherTypes[weather->type],
           weather->temperature,
           weather->humidity);
}

int main() {
    srand(time(NULL));
    DailyWeather forecast[DAYS];

    // Generate weather forecast for the next 30 days
    for (int i = 0; i < DAYS; i++) {
        generateWeather(&forecast[i]);
    }

    // Display the weather forecast
    printf("30-Day Weather Forecast:\n");
    printf("=========================\n");
    for (int i = 0; i < DAYS; i++) {
        displayWeather(&forecast[i], i);
    }

    // Find the hottest day
    int hottestDayIndex = 0;
    for (int i = 1; i < DAYS; i++) {
        if (forecast[i].temperature > forecast[hottestDayIndex].temperature) {
            hottestDayIndex = i;
        }
    }
    
    printf("\nThe hottest day is Day %d with %d°C.\n", hottestDayIndex + 1, forecast[hottestDayIndex].temperature);

    // Find the rainiest day
    int rainiestDayIndex = 0;
    for (int i = 1; i < DAYS; i++) {
        if (forecast[i].type == RAINY && forecast[i].humidity > forecast[rainiestDayIndex].humidity) {
            rainiestDayIndex = i;
        }
    }
    
    if (forecast[rainiestDayIndex].type == RAINY) {
        printf("The rainiest day is Day %d with %d%% humidity.\n", rainiestDayIndex + 1, forecast[rainiestDayIndex].humidity);
    } else {
        printf("There were no rainy days in the forecast.\n");
    }

    return 0;
}