//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int day;
    int temperature;
    int humidity;
    char condition[20];
} Weather;

void generateWeather(Weather* w) {
    // Generate random weather data for a single day
    w->temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
    w->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1);
    
    // Randomly assign weather conditions
    int conditionIndex = rand() % 5;
    switch (conditionIndex) {
        case 0:
            snprintf(w->condition, sizeof(w->condition), "Sunny");
            break;
        case 1:
            snprintf(w->condition, sizeof(w->condition), "Cloudy");
            break;
        case 2:
            snprintf(w->condition, sizeof(w->condition), "Rainy");
            break;
        case 3:
            snprintf(w->condition, sizeof(w->condition), "Snowy");
            break;
        case 4:
            snprintf(w->condition, sizeof(w->condition), "Windy");
            break;
    }
}

void printWeatherReport(Weather* forecast, int days) {
    printf("Weather Forecast for the Next %d Days:\n", days);
    printf("Day\tTemperature (°C)\tHumidity (%%)\tCondition\n");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < days; i++) {
        printf("%d\t%d\t\t\t%d\t\t%s\n", forecast[i].day, forecast[i].temperature, forecast[i].humidity, forecast[i].condition);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    
    Weather forecast[MAX_DAYS];
    
    // Generate weather data for the next 30 days
    for (int i = 0; i < MAX_DAYS; i++) {
        forecast[i].day = i + 1; // Days numbered from 1 to 30
        generateWeather(&forecast[i]);
    }
    
    // Print the weather report
    printWeatherReport(forecast, MAX_DAYS);
    
    // Analyze weather data
    int sunnyDays = 0, rainyDays = 0, snowyDays = 0;
    
    for (int i = 0; i < MAX_DAYS; i++) {
        if (strcmp(forecast[i].condition, "Sunny") == 0) {
            sunnyDays++;
        } else if (strcmp(forecast[i].condition, "Rainy") == 0) {
            rainyDays++;
        } else if (strcmp(forecast[i].condition, "Snowy") == 0) {
            snowyDays++;
        }
    }
    
    // Print analysis
    printf("\nWeather Analysis for the Next %d Days:\n", MAX_DAYS);
    printf("Total Sunny Days: %d\n", sunnyDays);
    printf("Total Rainy Days: %d\n", rainyDays);
    printf("Total Snowy Days: %d\n", snowyDays);
    
    // Calculate average temperature
    float avgTemperature = 0;
    for (int i = 0; i < MAX_DAYS; i++) {
        avgTemperature += forecast[i].temperature;
    }
    avgTemperature /= MAX_DAYS;
    
    printf("Average Temperature: %.2f °C\n", avgTemperature);
    
    return 0;
}