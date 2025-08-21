//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DAYS 7
#define MAX_WEATHER_TYPE 5

typedef struct {
    char description[30];
    int temperature;  // Fahrenheit
    int humidity;     // Percentage
} Weather;

void generateWeather(Weather *weather) {
    const char *descriptions[MAX_WEATHER_TYPE] = {
        "Sunny",
        "Cloudy",
        "Rainy",
        "Stormy",
        "Snowy"
    };

    weather->temperature = rand() % 61 + 20; // Random temp between 20 and 80
    weather->humidity = rand() % 101;         // Random humidity between 0 and 100
    strcpy(weather->description, descriptions[rand() % MAX_WEATHER_TYPE]);
}

void displayWeather(Weather *weather, int day) {
    printf("Day %d Weather Report:\n", day + 1);
    printf("Description: %s\n", weather->description);
    printf("Temperature: %d °F\n", weather->temperature);
    printf("Humidity: %d%%\n", weather->humidity);
    printf("------------------------------------------------\n");
}

int main() {
    srand(time(0));  // Seed the random number generator
    Weather forecast[MAX_DAYS];

    printf("Welcome to the Magical Weather Simulation!\n");
    printf("Generating weather forecast for the next %d days...\n", MAX_DAYS);
    printf("------------------------------------------------\n");

    for (int i = 0; i < MAX_DAYS; i++) {
        generateWeather(&forecast[i]);
    }

    for (int i = 0; i < MAX_DAYS; i++) {
        displayWeather(&forecast[i], i);
    }

    printf("Thank you for using the Magical Weather Simulation!\n");
    printf("Stay tuned for more fantastical forecasts!\n");

    return 0;
}