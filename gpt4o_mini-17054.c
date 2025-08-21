//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_DAYS 30
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int day;
    float temperature; // temperature in Celsius
    float humidity;    // humidity in percentage
    char description[50];
} Weather;

void generateWeatherReport(Weather *weather) {
    const char *descriptions[] = {
        "Sunny",
        "Cloudy",
        "Rainy",
        "Stormy",
        "Windy",
        "Snowy",
        "Foggy",
        "Chilly"
    };

    for (int i = 0; i < NUM_DAYS; i++) {
        weather[i].day = i + 1;
        weather[i].temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
        weather[i].humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;
        strcpy(weather[i].description, descriptions[rand() % (sizeof(descriptions) / sizeof(descriptions[0]))]);
    }
}

void printWeatherReport(Weather *weather) {
    printf("Weather Report for the Month:\n");
    printf("--------------------------------------\n");
    printf("%-5s %-12s %-10s %s\n", "Day", "Temperature", "Humidity", "Description");
    printf("--------------------------------------\n");

    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%-5d %-12.2f %-10.2f %s\n", 
            weather[i].day, 
            weather[i].temperature, 
            weather[i].humidity, 
            weather[i].description);
    }

    printf("--------------------------------------\n");
}

void analyzeWeather(Weather *weather) {
    float totalTemp = 0, totalHumidity = 0;
    int sunnyDays = 0, rainyDays = 0;

    for (int i = 0; i < NUM_DAYS; i++) {
        totalTemp += weather[i].temperature;
        totalHumidity += weather[i].humidity;

        if (strcmp(weather[i].description, "Sunny") == 0) {
            sunnyDays++;
        } else if (strcmp(weather[i].description, "Rainy") == 0) {
            rainyDays++;
        }
    }

    float avgTemp = totalTemp / NUM_DAYS;
    float avgHumidity = totalHumidity / NUM_DAYS;

    printf("Weather Analysis:\n");
    printf("Average Temperature: %.2f °C\n", avgTemp);
    printf("Average Humidity: %.2f %%\n", avgHumidity);
    printf("Number of Sunny Days: %d\n", sunnyDays);
    printf("Number of Rainy Days: %d\n", rainyDays);
}

int main() {
    srand(time(NULL));
    Weather weather[NUM_DAYS];

    generateWeatherReport(weather);
    printWeatherReport(weather);
    analyzeWeather(weather);

    return 0;
}