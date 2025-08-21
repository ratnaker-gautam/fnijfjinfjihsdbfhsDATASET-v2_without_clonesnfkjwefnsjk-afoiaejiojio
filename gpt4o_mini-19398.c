//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define TEMPERATURE_MIN -10
#define TEMPERATURE_MAX 35

typedef struct {
    char *condition;
    int temperature;
    int humidity;
} Weather;

void generateWeather(Weather *weather) {
    // Generate random weather conditions
    int condition = rand() % 3; // 0: Sunny, 1: Rainy, 2: Cloudy
    int temperature = (rand() % (TEMPERATURE_MAX - TEMPERATURE_MIN + 1)) + TEMPERATURE_MIN;
    int humidity = rand() % 101; // Humidity 0-100%

    switch (condition) {
        case 0:
            weather->condition = "Sunny";
            break;
        case 1:
            weather->condition = "Rainy";
            break;
        case 2:
            weather->condition = "Cloudy";
            break;
    }

    weather->temperature = temperature;
    weather->humidity = humidity;
}

void displayWeather(const Weather *weather, int day) {
    printf("Day %d: \n", day + 1);
    printf("Condition: %s\n", weather->condition);
    printf("Temperature: %d°C\n", weather->temperature);
    printf("Humidity: %d%%\n", weather->humidity);
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Weather weekWeather[DAYS];

    // Generate weather for each day
    for (int i = 0; i < DAYS; i++) {
        generateWeather(&weekWeather[i]);
    }

    // Display the week's weather
    printf("Weekly Weather Forecast:\n");
    printf("=========================\n");
    for (int i = 0; i < DAYS; i++) {
        displayWeather(&weekWeather[i], i);
    }

    printf("=========================\n");
    printf("Weather Summary:\n");
    
    // Summarize the weather conditions
    int sunnyDays = 0, rainyDays = 0, cloudyDays = 0;
    int totalTemperature = 0, totalHumidity = 0;

    for (int i = 0; i < DAYS; i++) {
        totalTemperature += weekWeather[i].temperature;
        totalHumidity += weekWeather[i].humidity;

        if (weekWeather[i].condition == "Sunny") sunnyDays++;
        else if (weekWeather[i].condition == "Rainy") rainyDays++;
        else if (weekWeather[i].condition == "Cloudy") cloudyDays++;
    }

    printf("Total Sunny Days: %d\n", sunnyDays);
    printf("Total Rainy Days: %d\n", rainyDays);
    printf("Total Cloudy Days: %d\n", cloudyDays);

    // Calculate average temperature and humidity
    printf("Average Temperature: %.2f°C\n", totalTemperature / (float)DAYS);
    printf("Average Humidity: %.2f%%\n", totalHumidity / (float)DAYS);

    return 0;
}