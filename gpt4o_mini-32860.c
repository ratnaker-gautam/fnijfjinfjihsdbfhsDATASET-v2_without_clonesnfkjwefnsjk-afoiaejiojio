//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30

typedef struct {
    int temperature; // in Celsius
    float humidity;  // in percentage
    float precipitation; // in mm
} Weather;

void generateWeatherReport(Weather *weather) {
    for (int i = 0; i < DAYS; i++) {
        // Randomly generate temperature between -10 and 35
        weather[i].temperature = rand() % 46 - 10; // from -10 to 35
        // Randomly generate humidity between 20% and 100%
        weather[i].humidity = (float)(rand() % 81 + 20); // from 20 to 100
        // Randomly generate precipitation, assuming light rain / snow
        weather[i].precipitation = (float)(rand() % 100); // from 0 to 100 mm
    }
}

void displayWeatherReport(Weather *weather) {
    printf("Weather Report for the Next %d Days\n", DAYS);
    printf("--------------------------------------------------\n");
    printf("Day\tTemperature (C)\tHumidity (%%)\tPrecipitation (mm)\n");
    printf("--------------------------------------------------\n");

    for (int i = 0; i < DAYS; i++) {
        printf("%d\t%d\t\t\t%.2f\t\t%.2f\n", i + 1, weather[i].temperature, weather[i].humidity, weather[i].precipitation);
    }
}

float calculateAverageTemperature(Weather *weather) {
    int totalTemperature = 0;
    for (int i = 0; i < DAYS; i++) {
        totalTemperature += weather[i].temperature;
    }
    return totalTemperature / (float)DAYS;
}

float calculateAverageHumidity(Weather *weather) {
    float totalHumidity = 0;
    for (int i = 0; i < DAYS; i++) {
        totalHumidity += weather[i].humidity;
    }
    return totalHumidity / DAYS;
}

float calculateTotalPrecipitation(Weather *weather) {
    float totalPrecipitation = 0;
    for (int i = 0; i < DAYS; i++) {
        totalPrecipitation += weather[i].precipitation;
    }
    return totalPrecipitation;
}

void displaySummary(Weather *weather) {
    float avgTemp = calculateAverageTemperature(weather);
    float avgHumidity = calculateAverageHumidity(weather);
    float totalPrecip = calculateTotalPrecipitation(weather);

    printf("\nSummary of the Weather Report:\n");
    printf("--------------------------------------------------\n");
    printf("Average Temperature: %.2f C\n", avgTemp);
    printf("Average Humidity: %.2f %%\n", avgHumidity);
    printf("Total Precipitation: %.2f mm\n", totalPrecip);
    printf("--------------------------------------------------\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Weather weather[DAYS];

    generateWeatherReport(weather);
    displayWeatherReport(weather);
    displaySummary(weather);

    return 0;
}