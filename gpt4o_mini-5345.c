//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define MAX_TEMP 40
#define MIN_TEMP -10

typedef struct {
    int day;
    int temperature;
    int humidity;
    char description[20];
} Weather;

void generateWeatherData(Weather *weatherData, int days) {
    const char *descriptions[] = {"Sunny", "Cloudy", "Rainy", "Windy", "Snowy"};
    
    for (int i = 0; i < days; i++) {
        weatherData[i].day = i + 1;
        weatherData[i].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
        weatherData[i].humidity = rand() % 101; // Humidity from 0 to 100%
        snprintf(weatherData[i].description, sizeof(weatherData[i].description), "%s", descriptions[rand() % 5]);
    }
}

void printWeatherData(const Weather *weatherData, int days) {
    printf("Weather Simulation for a Month:\n");
    printf("---------------------------------------------------\n");
    printf("| Day | Temperature | Humidity | Description      |\n");
    printf("---------------------------------------------------\n");
    
    for (int i = 0; i < days; i++) {
        printf("| %3d | %11d | %7d%% | %s            |\n", 
               weatherData[i].day, 
               weatherData[i].temperature, 
               weatherData[i].humidity, 
               weatherData[i].description);
    }
    
    printf("---------------------------------------------------\n");
}

float calculateAverageTemperature(const Weather *weatherData, int days) {
    int total = 0;
    for (int i = 0; i < days; i++) {
        total += weatherData[i].temperature;
    }
    return (float)total / days;
}

float calculateAverageHumidity(const Weather *weatherData, int days) {
    int total = 0;
    for (int i = 0; i < days; i++) {
        total += weatherData[i].humidity;
    }
    return (float)total / days;
}

int main() {
    srand(time(NULL));
    Weather weatherData[MAX_DAYS];
    generateWeatherData(weatherData, MAX_DAYS);
    
    printWeatherData(weatherData, MAX_DAYS);
    
    float avgTemp = calculateAverageTemperature(weatherData, MAX_DAYS);
    float avgHumidity = calculateAverageHumidity(weatherData, MAX_DAYS);
    
    printf("Average Temperature: %.2f°C\n", avgTemp);
    printf("Average Humidity: %.2f%%\n", avgHumidity);

    return 0;
}