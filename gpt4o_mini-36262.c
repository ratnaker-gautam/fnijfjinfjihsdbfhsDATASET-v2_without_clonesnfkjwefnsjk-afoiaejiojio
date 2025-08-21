//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 10
#define TEMPERATURE_MIN -10
#define TEMPERATURE_MAX 35
#define HUMIDITY_MIN 20
#define HUMIDITY_MAX 100

typedef struct {
    int day;
    float temperature;
    int humidity;
} WeatherData;

void generateWeatherData(WeatherData *data, int numDays);
void displayWeatherData(WeatherData *data, int numDays);
void displaySummary(WeatherData *data, int numDays);
float calculateAverageTemperature(WeatherData *data, int numDays);
float calculateAverageHumidity(WeatherData *data, int numDays);
void generateWeatherReport(WeatherData *data, int numDays);

int main() {
    WeatherData weather[DAYS];
    generateWeatherData(weather, DAYS);
    displayWeatherData(weather, DAYS);
    displaySummary(weather, DAYS);
    
    return 0;
}

void generateWeatherData(WeatherData *data, int numDays) {
    srand(time(NULL));
    for (int i = 0; i < numDays; i++) {
        data[i].day = i + 1;
        data[i].temperature = TEMPERATURE_MIN + (rand() % (TEMPERATURE_MAX - TEMPERATURE_MIN + 1));
        data[i].humidity = HUMIDITY_MIN + (rand() % (HUMIDITY_MAX - HUMIDITY_MIN + 1));
    }
}

void displayWeatherData(WeatherData *data, int numDays) {
    printf("Day\tTemperature (°C)\tHumidity (%%)\n");
    printf("----------------------------------------\n");
    for (int i = 0; i < numDays; i++) {
        printf("%d\t%.1f\t\t\t%d\n", data[i].day, data[i].temperature, data[i].humidity);
    }
}

void displaySummary(WeatherData *data, int numDays) {
    float averageTemp = calculateAverageTemperature(data, numDays);
    float averageHumidity = calculateAverageHumidity(data, numDays);
    printf("\nWeather Summary:\n");
    printf("Average Temperature: %.2f °C\n", averageTemp);
    printf("Average Humidity: %.2f %%\n", averageHumidity);

    generateWeatherReport(data, numDays);
}

float calculateAverageTemperature(WeatherData *data, int numDays) {
    float totalTemp = 0;
    for (int i = 0; i < numDays; i++) {
        totalTemp += data[i].temperature;
    }
    return totalTemp / numDays;
}

float calculateAverageHumidity(WeatherData *data, int numDays) {
    float totalHumidity = 0;
    for (int i = 0; i < numDays; i++) {
        totalHumidity += data[i].humidity;
    }
    return totalHumidity / numDays;
}

void generateWeatherReport(WeatherData *data, int numDays) {
    printf("\nWeather Report for the Next %d Days:\n", numDays);
    for (int i = 0; i < numDays; i++) {
        if (data[i].temperature > 30) {
            printf("Day %d: Hot day expected with %.1f °C!\n", data[i].day, data[i].temperature);
        } else if (data[i].temperature < 0) {
            printf("Day %d: Cold day expected with %.1f °C!\n", data[i].day, data[i].temperature);
        } else {
            printf("Day %d: Mild day expected with %.1f °C.\n", data[i].day, data[i].temperature);
        }

        if (data[i].humidity > 80) {
            printf("High humidity of %d%%, expect possible rain!\n", data[i].humidity);
        } else if (data[i].humidity < 30) {
            printf("Low humidity of %d%%, expect dry conditions!\n", data[i].humidity);
        } else {
            printf("Moderate humidity of %d%%, conditions normal.\n", data[i].humidity);
        }
        printf("----------------------------------------\n");
    }
}