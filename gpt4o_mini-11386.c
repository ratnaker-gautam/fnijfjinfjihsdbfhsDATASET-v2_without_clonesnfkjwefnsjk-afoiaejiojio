//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define NUM_CITIES 5

typedef struct {
    char name[20];
    float temperature[NUM_DAYS]; // daily temperatures
    float humidity[NUM_DAYS];     // daily humidity
} City;

void generateWeatherData(City *city) {
    srand(time(NULL));

    for (int i = 0; i < NUM_DAYS; i++) {
        city->temperature[i] = (rand() % 40) + (float)(rand() % 100) / 100; // Random temperature between 0 to 40
        city->humidity[i] = (rand() % 100) + (float)(rand() % 100) / 100;    // Random humidity between 0 to 100
    }
}

void printWeatherReport(City *city) {
    printf("Weather report for %s:\n", city->name);
    printf("Day\tTemperature (°C)\tHumidity (%%)\n");
    for (int i = 0; i < NUM_DAYS; i++) {
        printf("%d\t%.2f\t\t\t%.2f\n", i + 1, city->temperature[i], city->humidity[i]);
    }
    printf("\n");
}

void calculateAverageWeather(City *city) {
    float totalTemperature = 0;
    float totalHumidity = 0;

    for (int i = 0; i < NUM_DAYS; i++) {
        totalTemperature += city->temperature[i];
        totalHumidity += city->humidity[i];
    }

    printf("Average temperature for %s: %.2f°C\n", city->name, totalTemperature / NUM_DAYS);
    printf("Average humidity for %s: %.2f%%\n\n", city->name, totalHumidity / NUM_DAYS);
}

void simulateWeather() {
    City cities[NUM_CITIES] = {
        {"New York"},
        {"Los Angeles"},
        {"Chicago"},
        {"Houston"},
        {"Seattle"}
    };

    for (int i = 0; i < NUM_CITIES; i++) {
        generateWeatherData(&cities[i]);
        printWeatherReport(&cities[i]);
        calculateAverageWeather(&cities[i]);
    }
}

int main() {
    simulateWeather();

    printf("Weather simulation completed successfully!\n");
    return 0;
}