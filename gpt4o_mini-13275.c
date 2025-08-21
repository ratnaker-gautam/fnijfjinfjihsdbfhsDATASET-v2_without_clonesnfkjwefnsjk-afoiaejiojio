//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DAYS 30
#define MAX_DESCRIPTION_LENGTH 50

typedef struct {
    char date[11]; // Format: YYYY-MM-DD
    float temperature; // in Celsius
    float humidity; // in percentage
    float wind_speed; // in km/h
    char condition[MAX_DESCRIPTION_LENGTH]; // Weather condition
} WeatherData;

void generateRandomWeather(WeatherData *weather) {
    // Random temperature between -10 and 35
    weather->temperature = (rand() % 460) / 10.0 - 10.0; 
    // Random humidity between 10 and 100
    weather->humidity = (rand() % 910) / 10.0 + 10.0; 
    // Random wind speed between 0 and 100
    weather->wind_speed = (rand() % 101); 

    // Random weather conditions
    const char *conditions[] = {
        "Sunny",
        "Cloudy",
        "Rainy",
        "Stormy",
        "Snowy",
        "Windy"
    };
    strcpy(weather->condition, conditions[rand() % 6]);
}

void generateDate(char *date, int day) {
    // Simple date generation for the current month
    snprintf(date, 11, "2023-10-%02d", day);
}

void displayWeather(const WeatherData *weather) {
    printf("Date: %s\n", weather->date);
    printf("Temperature: %.1f °C\n", weather->temperature);
    printf("Humidity: %.1f%%\n", weather->humidity);
    printf("Wind Speed: %.1f km/h\n", weather->wind_speed);
    printf("Condition: %s\n\n", weather->condition);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    WeatherData weatherData[MAX_DAYS];

    printf("Weather Simulation for October 2023:\n");
    printf("=====================================\n");

    for (int i = 0; i < MAX_DAYS; i++) {
        generateDate(weatherData[i].date, i + 1);
        generateRandomWeather(&weatherData[i]);
        displayWeather(&weatherData[i]);
    }

    printf("Weather simulation completed. Have a great day outdoors!\n");

    return 0;
}