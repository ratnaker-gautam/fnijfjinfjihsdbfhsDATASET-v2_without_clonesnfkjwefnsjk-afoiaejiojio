//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int day;
    int temperature;
    int humidity;
} Weather;

void generateWeatherData(Weather *forecast, int size) {
    srand(time(NULL)); // Seed random number generator
    
    for (int i = 0; i < size; i++) {
        forecast[i].day = i + 1;
        forecast[i].temperature = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;
        forecast[i].humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;
    }
}

void displayWeatherData(const Weather *forecast, int size) {
    printf("Weather Forecast for the Next %d Days:\n", size);
    printf("-------------------------------------------------\n");
    printf("Day\tTemperature (°C)\tHumidity (%%)\n");
    printf("-------------------------------------------------\n");
    
    for (int i = 0; i < size; i++) {
        printf("%d\t%d\t\t\t%d\n", forecast[i].day, forecast[i].temperature, forecast[i].humidity);
    }
    printf("-------------------------------------------------\n");
}

void analyzeWeatherData(const Weather *forecast, int size) {
    int totalTemperature = 0;
    int totalHumidity = 0;
    int hotDays = 0;
    int humidDays = 0;

    for (int i = 0; i < size; i++) {
        totalTemperature += forecast[i].temperature;
        totalHumidity += forecast[i].humidity;

        if (forecast[i].temperature > 30) {
            hotDays++;
        }
        if (forecast[i].humidity > 70) {
            humidDays++;
        }
    }

    float averageTemperature = (float)totalTemperature / size;
    float averageHumidity = (float)totalHumidity / size;

    printf("Weather Analysis:\n");
    printf("-------------------------------------------------\n");
    printf("Average Temperature: %.2f °C\n", averageTemperature);
    printf("Average Humidity: %.2f %%\n", averageHumidity);
    printf("Days with Temperature above 30 °C: %d\n", hotDays);
    printf("Days with Humidity above 70 %%: %d\n", humidDays);
    printf("-------------------------------------------------\n");
}

int main() {
    Weather weeklyForecast[DAYS];

    generateWeatherData(weeklyForecast, DAYS);
    displayWeatherData(weeklyForecast, DAYS);
    analyzeWeatherData(weeklyForecast, DAYS);

    return 0;
}