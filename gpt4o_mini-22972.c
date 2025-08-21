//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7

typedef struct {
    int day;
    float temperature; // in degrees Celsius
    float humidity;    // in percentage
    float precipitation; // in mm
} Weather;

void generateWeather(Weather *w) {
    for (int i = 0; i < DAYS; ++i) {
        w[i].day = i + 1;
        w[i].temperature = (rand() % 41) - 10; // Temperature from -10 to 30
        w[i].humidity = (rand() % 101);        // Humidity from 0% to 100%
        w[i].precipitation = (rand() % 21);    // Precipitation from 0 to 20 mm
    }
}

void printWeather(const Weather *w) {
    printf("Weekly Weather Report:\n");
    printf("-----------------------\n");
    printf("Day\tTemperature (C)\tHumidity (%%)\tPrecipitation (mm)\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < DAYS; ++i) {
        printf("%d\t%.1f\t\t\t%.1f\t\t%.1f\n", w[i].day, w[i].temperature, w[i].humidity, w[i].precipitation);
    }
}

void displaySummary(const Weather *w) {
    float avgTemp = 0, avgHumidity = 0, totalPrecipitation = 0;
    for (int i = 0; i < DAYS; ++i) {
        avgTemp += w[i].temperature;
        avgHumidity += w[i].humidity;
        totalPrecipitation += w[i].precipitation;
    }
    avgTemp /= DAYS;
    avgHumidity /= DAYS;

    printf("\nWeather Summary:\n");
    printf("-----------------------\n");
    printf("Average Temperature: %.1f C\n", avgTemp);
    printf("Average Humidity: %.1f %%\n", avgHumidity);
    printf("Total Precipitation: %.1f mm\n", totalPrecipitation);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Weather weekWeather[DAYS];
    
    generateWeather(weekWeather);
    printWeather(weekWeather);
    displaySummary(weekWeather);

    return 0;
}