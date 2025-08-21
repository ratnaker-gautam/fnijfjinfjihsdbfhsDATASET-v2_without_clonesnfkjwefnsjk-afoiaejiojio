//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_YEAR 365
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10

typedef struct {
    int day;
    int month;
    int year;
    float temperature;
    float humidity;
} WeatherData;

void generateWeatherData(WeatherData* data, int count) {
    for (int i = 0; i < count; i++) {
        data[i].day = (rand() % 28) + 1; // Days from 1 to 28
        data[i].month = (rand() % 12) + 1; // Months from 1 to 12
        data[i].year = 2023;
        data[i].temperature = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;
        data[i].humidity = (rand() % 101); // Humidity from 0% to 100%
    }
}

void printWeatherData(const WeatherData* data, int count) {
    printf("\n--- Weather Data for 2023 ---\n");
    printf("Day\tMonth\tTemperature (°C)\tHumidity (%%)\n");
    printf("---------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%d\t%d\t%.2f\t\t\t%.2f\n", data[i].day, data[i].month, data[i].temperature, data[i].humidity);
    }

    printf("---------------------------------------------------\n");
}

float calculateAverageTemperature(const WeatherData* data, int count) {
    float totalTemperature = 0;
    for (int i = 0; i < count; i++) {
        totalTemperature += data[i].temperature;
    }
    return totalTemperature / count;
}

float calculateAverageHumidity(const WeatherData* data, int count) {
    float totalHumidity = 0;
    for (int i = 0; i < count; i++) {
        totalHumidity += data[i].humidity;
    }
    return totalHumidity / count;
}

void displaySummary(const WeatherData* data, int count) {
    float avgTemp = calculateAverageTemperature(data, count);
    float avgHumidity = calculateAverageHumidity(data, count);

    printf("\n--- Weather Summary for 2023 ---\n");
    printf("Average Temperature: %.2f °C\n", avgTemp);
    printf("Average Humidity: %.2f %%\n", avgHumidity);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    int daysToSimulate = 30; // Simulating for 30 days
    WeatherData* weatherData = (WeatherData*)malloc(sizeof(WeatherData) * daysToSimulate);

    if (weatherData == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    generateWeatherData(weatherData, daysToSimulate);
    printWeatherData(weatherData, daysToSimulate);
    displaySummary(weatherData, daysToSimulate);

    free(weatherData); // Release the allocated memory
    return 0;
}