//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CITIES 10
#define DAYS 7

typedef struct {
    char name[50];
    float temperature[DAYS];
    float humidity[DAYS];
    float precipitation[DAYS];
} WeatherData;

void generateRandomWeather(WeatherData *city) {
    for (int i = 0; i < DAYS; i++) {
        city->temperature[i] = (float)(rand() % 150 - 50);  // Temperature between -50 and 100
        city->humidity[i] = (float)(rand() % 101);           // Humidity percentage 0 to 100
        city->precipitation[i] = (float)(rand() % 100);       // Precipitation between 0 to 100 mm
    }
}

void displayWeather(const WeatherData *city) {
    printf("Weather data for %s:\n", city->name);
    printf("Day\tTemperature (°C)\tHumidity (%%)\tPrecipitation (mm)\n");
    for (int i = 0; i < DAYS; i++) {
        printf("%d\t%.2f\t\t\t%.2f\t\t%.2f\n", i + 1, city->temperature[i],
               city->humidity[i], city->precipitation[i]);
    }
    printf("\n");
}

void generateCities(WeatherData cities[], int numOfCities) {
    const char *cityNames[MAX_CITIES] = {
        "New York", "London", "Tokyo", "Sydney", "Moscow",
        "Paris", "Berlin", "Beijing", "Dubai", "Rio de Janeiro"
    };

    for (int i = 0; i < numOfCities; i++) {
        strcpy(cities[i].name, cityNames[i % 10]);
        generateRandomWeather(&cities[i]);
    }
}

void averageWeather(const WeatherData *cities, int numOfCities) {
    printf("Average Weather Data for %d Cities over %d Days:\n", numOfCities, DAYS);
    printf("Day\tAvg Temperature (°C)\tAvg Humidity (%%)\tAvg Precipitation (mm)\n");
    for (int i = 0; i < DAYS; i++) {
        float avgTemp = 0, avgHumidity = 0, avgPrecipitation = 0;
        for (int j = 0; j < numOfCities; j++) {
            avgTemp += cities[j].temperature[i];
            avgHumidity += cities[j].humidity[i];
            avgPrecipitation += cities[j].precipitation[i];
        }
        avgTemp /= numOfCities;
        avgHumidity /= numOfCities;
        avgPrecipitation /= numOfCities;

        printf("%d\t%.2f\t\t\t%.2f\t\t%.2f\n", i + 1, avgTemp, avgHumidity, avgPrecipitation);
    }
}

int main() {
    srand(time(NULL));
    WeatherData cities[MAX_CITIES];
    int numOfCities = 5; // Adjust the number of cities to simulate
  
    generateCities(cities, numOfCities);
  
    for (int i = 0; i < numOfCities; i++) {
        displayWeather(&cities[i]);
    }
  
    averageWeather(cities, numOfCities);
  
    return 0;
}