//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 10

typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY,
    SNOWY
} WeatherType;

const char *weatherDescriptions[] = {
    "Sunny with clear skies. A perfect day for a picnic!",
    "Cloudy with a slight chance of rain. Don't forget your umbrella!",
    "Rainy and wet. This is a day for staying indoors.",
    "Stormy! Better batten down the hatches, folks!",
    "Snowy! Time for snowmen and hot chocolate!"
};

WeatherType generateRandomWeather() {
    return rand() % 5; // Generates a number between 0 and 4
}

void displayWeatherForecast(WeatherType weather, int day) {
    printf("Day %d: ", day + 1);
    switch (weather) {
        case SUNNY:
            printf("☀️ %s\n", weatherDescriptions[SUNNY]);
            break;
        case CLOUDY:
            printf("☁️ %s\n", weatherDescriptions[CLOUDY]);
            break;
        case RAINY:
            printf("🌧️ %s\n", weatherDescriptions[RAINY]);
            break;
        case STORMY:
            printf("⛈️ %s\n", weatherDescriptions[STORMY]);
            break;
        case SNOWY:
            printf("❄️ %s\n", weatherDescriptions[SNOWY]);
            break;
        default:
            printf("Unknown weather type!\n");
    }
}

void simulateWeatherForecast(int numDays) {
    printf("Welcome to the Weather Simulation Program!\n");
    printf("Here’s the 10-day weather forecast:\n\n");

    for (int day = 0; day < numDays; day++) {
        WeatherType weather = generateRandomWeather();
        displayWeatherForecast(weather, day);
    }

    printf("\nRemember, weather can be surprising! Stay prepared!\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    simulateWeatherForecast(NUM_DAYS);
    return 0;
}