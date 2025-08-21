//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0

typedef struct {
    int day;
    float temperature;
    float humidity;
    char condition[10];
} Weather;

void generateWeatherData(Weather *weatherArray, int days) {
    const char *conditions[] = {"Sunny", "Rainy", "Cloudy", "Snowy", "Windy"};
    srand(time(NULL));

    for (int i = 0; i < days; i++) {
        weatherArray[i].day = i + 1;
        weatherArray[i].temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP + (rand() % 100) / 100.0;
        weatherArray[i].humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY + (rand() % 100) / 100.0;
        strcpy(weatherArray[i].condition, conditions[rand() % 5]);
    }
}

void printWeatherData(Weather *weatherArray, int days) {
    printf(" Weather Data for the Month\n");
    printf("-----------------------------\n");
    printf("Day\tTemperature\tHumidity\tCondition\n");
    printf("-----------------------------------------------------\n");
    
    for (int i = 0; i < days; i++) {
        printf("%d\t%.2f °C\t\t%.2f %%\t\t%s\n", weatherArray[i].day, 
               weatherArray[i].temperature, 
               weatherArray[i].humidity, 
               weatherArray[i].condition);
    }
}

void analyzeWeatherData(Weather *weatherArray, int days) {
    float totalTemperature = 0;
    float totalHumidity = 0;
    int sunnyDays = 0;
    int rainyDays = 0;

    for (int i = 0; i < days; i++) {
        totalTemperature += weatherArray[i].temperature;
        totalHumidity += weatherArray[i].humidity;

        if (strcmp(weatherArray[i].condition, "Sunny") == 0)
            sunnyDays++;
        else if (strcmp(weatherArray[i].condition, "Rainy") == 0)
            rainyDays++;
    }

    printf("\nWeather Analysis for the Month\n");
    printf("---------------------------------\n");
    printf("Average Temperature: %.2f °C\n", totalTemperature / days);
    printf("Average Humidity: %.2f %%\n", totalHumidity / days);
    printf("Number of Sunny Days: %d\n", sunnyDays);
    printf("Number of Rainy Days: %d\n", rainyDays);
}

int main() {
    Weather weatherArray[DAYS];
    
    generateWeatherData(weatherArray, DAYS);
    printWeatherData(weatherArray, DAYS);
    analyzeWeatherData(weatherArray, DAYS);

    return 0;
}