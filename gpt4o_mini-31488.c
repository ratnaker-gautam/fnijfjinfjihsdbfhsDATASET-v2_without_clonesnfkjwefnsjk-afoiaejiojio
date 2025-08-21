//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 10
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef enum { SUNNY, CLOUDY, RAINY, SNOWY } WeatherType;

typedef struct {
    int day;
    WeatherType weather;
    int temperature;
    int humidity;
} WeatherData;

const char* weatherTypeToString(WeatherType type) {
    switch (type) {
        case SUNNY: return "Sunny";
        case CLOUDY: return "Cloudy";
        case RAINY: return "Rainy";
        case SNOWY: return "Snowy";
        default: return "Unknown";
    }
}

WeatherData generateWeather(int day) {
    WeatherData data;
    data.day = day;

    int randomWeather = rand() % 4;
    data.weather = (WeatherType)randomWeather;

    if (data.weather == SUNNY) {
        data.temperature = (rand() % (MAX_TEMP - 20)) + 20; // Warmer temperatures
        data.humidity = (rand() % (MAX_HUMIDITY - 30)) + 30; // Lower humidity
    } else if (data.weather == CLOUDY) {
        data.temperature = (rand() % (MAX_TEMP - 10)) + 10; // Moderate temperatures
        data.humidity = (rand() % (MAX_HUMIDITY - 20)) + 20; // Moderate humidity
    } else if (data.weather == RAINY) {
        data.temperature = (rand() % (MAX_TEMP - 15)) + 15; // Slightly cooler
        data.humidity = (rand() % (MAX_HUMIDITY - 10)) + 60; // High humidity
    } else if (data.weather == SNOWY) {
        data.temperature = (rand() % (0 - MIN_TEMP)) + MIN_TEMP; // Cold temperatures
        data.humidity = (rand() % (MAX_HUMIDITY - 40)) + 40; // Variable humidity
    }

    return data;
}

void printWeatherReport(WeatherData report) {
    printf("Day %d: ", report.day);
    printf("Weather: %s, ", weatherTypeToString(report.weather));
    printf("Temperature: %d°C, ", report.temperature);
    printf("Humidity: %d%%\n", report.humidity);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    WeatherData weekWeather[MAX_DAYS];
    
    printf("Weather Simulation Report\n");
    printf("=========================\n");

    for (int i = 0; i < MAX_DAYS; i++) {
        weekWeather[i] = generateWeather(i + 1);
        printWeatherReport(weekWeather[i]);
    }

    printf("=========================\n");

    return 0;
}