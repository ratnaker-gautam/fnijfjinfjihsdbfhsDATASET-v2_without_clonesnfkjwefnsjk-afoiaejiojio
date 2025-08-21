//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DAYS_IN_WEEK 7
#define TOTAL_CITIES 5
#define WEATHER_CONDITIONS 3

typedef struct {
    char cityName[50];
    char condition[WEATHER_CONDITIONS][20];
    int temperature; // Celsius
} Weather;

void initializeWeather(Weather *weather) {
    strcpy(weather[0].cityName, "Sunnyvale");
    strcpy(weather[0].condition[0], "Sunny");
    strcpy(weather[0].condition[1], "Cloudy");
    strcpy(weather[0].condition[2], "Rainy");
    
    strcpy(weather[1].cityName, "Rainy City");
    strcpy(weather[1].condition[0], "Sunny");
    strcpy(weather[1].condition[1], "Cloudy");
    strcpy(weather[1].condition[2], "Rainy");
    
    strcpy(weather[2].cityName, "Snowy Town");
    strcpy(weather[2].condition[0], "Sunny");
    strcpy(weather[2].condition[1], "Cloudy");
    strcpy(weather[2].condition[2], "Snowy");
    
    strcpy(weather[3].cityName, "Windy Ville");
    strcpy(weather[3].condition[0], "Sunny");
    strcpy(weather[3].condition[1], "Windy");
    strcpy(weather[3].condition[2], "Rainy");
    
    strcpy(weather[4].cityName, "Fog City");
    strcpy(weather[4].condition[0], "Foggy");
    strcpy(weather[4].condition[1], "Cloudy");
    strcpy(weather[4].condition[2], "Sunny");
}

int getRandomTemperature() {
    return rand() % (35 - (-10) + 1) - 10; // Random temp between -10 and 35
}

void generateWeatherForecast(Weather *weather) {
    printf("Weather Forecast:\n");

    for (int i = 0; i < TOTAL_CITIES; i++) {
        weather[i].temperature = getRandomTemperature();
        int randomConditionIndex = rand() % WEATHER_CONDITIONS;
        
        printf("City: %s\n", weather[i].cityName);
        printf("Condition: %s\n", weather[i].condition[randomConditionIndex]);
        printf("Temperature: %d°C\n\n", weather[i].temperature);
    }
}

void displayWeeklyForecast(Weather *weather) {
    printf("\nWeekly Weather Forecast:\n");

    for (int day = 0; day < DAYS_IN_WEEK; day++) {
        printf("Day %d:\n", day + 1);
        
        for (int city = 0; city < TOTAL_CITIES; city++) {
            weather[city].temperature = getRandomTemperature();
            int randomConditionIndex = rand() % WEATHER_CONDITIONS;
            
            printf("City: %s - Condition: %s, Temperature: %d°C\n", 
                   weather[city].cityName, 
                   weather[city].condition[randomConditionIndex], 
                   weather[city].temperature);
        }
        
        printf("\n");
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    Weather weather[TOTAL_CITIES];

    initializeWeather(weather);
    generateWeatherForecast(weather);
    displayWeeklyForecast(weather);

    return 0;
}