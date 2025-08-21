//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7

typedef struct {
    int day;
    int temperature; // in Celsius
    int humidity;    // percentage
    char weatherType[20]; // e.g., "Sunny", "Rainy", "Cloudy"
} Weather;

void generateWeather(Weather *forecast, int num_days);
void printWeatherForecast(const Weather *forecast, int num_days);
void simulateWeather(Weather *forecast, int num_days);
void printDayWeather(const Weather *day);

int main() {
    Weather forecast[NUM_DAYS];

    srand(time(0)); // Seed the random number generator

    generateWeather(forecast, NUM_DAYS);
    printWeatherForecast(forecast, NUM_DAYS);

    return 0;
}

void generateWeather(Weather *forecast, int num_days) {
    for (int i = 0; i < num_days; i++) {
        forecast[i].day = i + 1; // Days are 1-indexed

        // Generate random temperature between -10 to 35 degrees Celsius
        forecast[i].temperature = (rand() % 46) - 10;

        // Generate random humidity between 20 to 100 percent
        forecast[i].humidity = (rand() % 81) + 20;

        // Assign weather type based on randomness
        int weather = rand() % 3; // 0, 1, 2 for different weather types
        switch (weather) {
            case 0:
                snprintf(forecast[i].weatherType, 20, "Sunny");
                break;
            case 1:
                snprintf(forecast[i].weatherType, 20, "Rainy");
                break;
            case 2:
                snprintf(forecast[i].weatherType, 20, "Cloudy");
                break;
            default:
                snprintf(forecast[i].weatherType, 20, "Unknown");
                break;
        }
    }
}

void printWeatherForecast(const Weather *forecast, int num_days) {
    printf("Weather Forecast for the Next %d Days:\n", num_days);
    printf("-------------------------------------------------\n");
    for (int i = 0; i < num_days; i++) {
        printDayWeather(&forecast[i]);
    }
    printf("-------------------------------------------------\n");
}

void printDayWeather(const Weather *day) {
    printf("Day %d: Temperature: %d°C, Humidity: %d%%, Weather: %s\n",
           day->day, day->temperature, day->humidity, day->weatherType);
}