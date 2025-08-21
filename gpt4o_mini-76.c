//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define TEMPERATURE_MIN -10
#define TEMPERATURE_MAX 35
#define HUMIDITY_MIN 20
#define HUMIDITY_MAX 100
#define PRECIPITATION_CHANCE 30 // 30% chance of rain

typedef struct {
    int day;
    int temperature;
    int humidity;
    int precipitation; // 0 = none, 1 = rain
} WeatherData;

void generateWeatherData(WeatherData *data, int day) {
    data->day = day;
    data->temperature = rand() % (TEMPERATURE_MAX - TEMPERATURE_MIN + 1) + TEMPERATURE_MIN;
    data->humidity = rand() % (HUMIDITY_MAX - HUMIDITY_MIN + 1) + HUMIDITY_MIN;
    data->precipitation = (rand() % 100) < PRECIPITATION_CHANCE ? 1 : 0;
}

void printWeatherData(WeatherData *data) {
    printf("Day: %2d | Temperature: %3d°C | Humidity: %3d%% | Precipitation: %s\n",
           data->day,
           data->temperature,
           data->humidity,
           data->precipitation ? "Rain" : "None");
}

void calculateStatistics(WeatherData *data, float *avgTemp, float *avgHumidity, int *totalRainyDays) {
    int totalTemp = 0;
    int totalHumidity = 0;
    *totalRainyDays = 0;

    for (int i = 0; i < DAYS; i++) {
        totalTemp += data[i].temperature;
        totalHumidity += data[i].humidity;
        if (data[i].precipitation) {
            (*totalRainyDays)++;
        }
    }

    *avgTemp = (float)totalTemp / DAYS;
    *avgHumidity = (float)totalHumidity / DAYS;
}

int main() {
    srand(time(NULL)); // Seed random number generator

    WeatherData weatherData[DAYS];
    for (int day = 0; day < DAYS; day++) {
        generateWeatherData(&weatherData[day], day + 1);
    }

    printf("Weather Simulation for the Month:\n");
    printf("===================================\n");
    for (int day = 0; day < DAYS; day++) {
        printWeatherData(&weatherData[day]);
    }
    
    float avgTemp, avgHumidity;
    int totalRainyDays;
    calculateStatistics(weatherData, &avgTemp, &avgHumidity, &totalRainyDays);

    printf("\nStatistics for the Month:\n");
    printf("==========================\n");
    printf("Average Temperature: %.2f°C\n", avgTemp);
    printf("Average Humidity: %.2f%%\n", avgHumidity);
    printf("Total Rainy Days: %d\n", totalRainyDays);
    printf("===================================\n");

    return 0;
}