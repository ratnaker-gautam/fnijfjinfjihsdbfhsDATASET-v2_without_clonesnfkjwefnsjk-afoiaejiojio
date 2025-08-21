//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define WEATHER_TYPES 4

const char *weatherDescriptions[WEATHER_TYPES] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Stormy"
};

typedef struct {
    int day;
    float temperature;
    int humidity;
    const char *weatherType;
} Weather;

void printWeatherSummary(Weather *forecast) {
    printf("Weather Forecast Summary:\n");
    printf("Day\tTemperature (°C)\tHumidity (%%)\tWeather Type\n");
    for(int i = 0; i < DAYS; i++) {
        printf("%d\t%.1f\t\t\t%d\t\t%s\n", 
                forecast[i].day, 
                forecast[i].temperature, 
                forecast[i].humidity, 
                forecast[i].weatherType);
    }
}

void generateWeatherForecast(Weather *forecast) {
    srand(time(NULL));  // Seed random number generator
    for (int i = 0; i < DAYS; i++) {
        forecast[i].day = i + 1;
        forecast[i].temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
        forecast[i].humidity = rand() % (MAX_HUMIDITY + 1);
        forecast[i].weatherType = weatherDescriptions[rand() % WEATHER_TYPES];
    }
}

void analyzeWeather(Weather *forecast) {
    int sunnyDays = 0;
    float avgTemperature = 0.0;
    float maxTemperature = MIN_TEMP - 1;
    float minTemperature = MAX_TEMP + 1;

    for (int i = 0; i < DAYS; i++) {
        avgTemperature += forecast[i].temperature;
        if (forecast[i].temperature > maxTemperature) {
            maxTemperature = forecast[i].temperature;
        }
        if (forecast[i].temperature < minTemperature) {
            minTemperature = forecast[i].temperature;
        }
        if (forecast[i].weatherType == weatherDescriptions[0]) {
            sunnyDays++;
        }
    }

    avgTemperature /= DAYS;
    
    printf("\nWeather Analysis:\n");
    printf("Total Sunny Days: %d\n", sunnyDays);
    printf("Average Temperature: %.2f°C\n", avgTemperature);
    printf("Maximum Temperature: %.2f°C\n", maxTemperature);
    printf("Minimum Temperature: %.2f°C\n", minTemperature);
}

int main() {
    Weather forecast[DAYS];

    generateWeatherForecast(forecast);
    printWeatherSummary(forecast);
    analyzeWeather(forecast);

    return 0;
}