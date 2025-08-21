//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MONTHS 12

typedef struct Weather {
    float temperature;
    int humidity;
} Weather;

void generateRandomWeatherData(Weather* weatherData) {
    srand(time(NULL));
    for (int i = 0; i < MONTHS; i++) {
        weatherData[i].temperature = rand() % 100 + 32; // random temperature between 32 and 100 F
        weatherData[i].humidity = rand() % 101; // random humidity between 0 and 100%
    }
}

void printWeatherData(const Weather* weatherData) {
    for (int i = 0; i < MONTHS; i++) {
        printf("\nMonth %d:\n", i + 1);
        printf("Temperature: %.2f F\n", weatherData[i].temperature);
        printf("Humidity: %.2f %%\n", weatherData[i].humidity / 100.0);
    }
}

void calculateYearlyAverage(const Weather* weatherData, float* avgTemperature, float* avgHumidity) {
    float temperatureSum = 0;
    int humiditySum = 0;

    for (int i = 0; i < MONTHS; i++) {
        temperatureSum += weatherData[i].temperature;
        humiditySum += weatherData[i].humidity;
    }

    *avgTemperature = temperatureSum / MONTHS;
    *avgHumidity = humiditySum / MONTHS;
}

int main() {
    Weather weatherData[MONTHS];
    float avgTemperature, avgHumidity;

    printf("Random Weather Station Simulation\n");
    generateRandomWeatherData(weatherData);
    printWeatherData(weatherData);

    calculateYearlyAverage(weatherData, &avgTemperature, &avgHumidity);
    printf("\nYearly Average:\n");
    printf("Temperature: %.2f F\n", avgTemperature);
    printf("Humidity: %.2f %%\n", avgHumidity * 100.0);

    return 0;
}