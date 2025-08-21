//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10

typedef struct {
    int day;
    int temperature;
    int humidity; // Percentage
    char condition[20]; // Clear, Rainy, Cloudy, etc.
} Weather;

void generateWeatherData(Weather *weather) {
    srand(time(NULL)); // Seed the random number generator

    for (int i = 0; i < DAYS; i++) {
        weather[i].day = i + 1;
        weather[i].temperature = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;
        weather[i].humidity = rand() % 101; // Random humidity between 0 to 100%

        // Randomly set weather conditions
        int conditionIndex = rand() % 4;
        switch (conditionIndex) {
            case 0: 
                sprintf(weather[i].condition, "Clear");
                break;
            case 1: 
                sprintf(weather[i].condition, "Rainy");
                break;
            case 2: 
                sprintf(weather[i].condition, "Cloudy");
                break;
            case 3: 
                sprintf(weather[i].condition, "Windy");
                break;
        }
    }
}

void displayWeatherData(Weather *weather) {
    printf("\nWeekly Weather Forecast:\n");
    printf("------------------------\n");
    printf("Day\tTemperature\tHumidity\tCondition\n");
    printf("--------------------------------------------\n");

    for (int i = 0; i < DAYS; i++) {
        printf("%d\t%d°C\t\t%d%%\t\t%s\n", 
               weather[i].day, 
               weather[i].temperature, 
               weather[i].humidity, 
               weather[i].condition);
    }
}

void suggestActivities(Weather *weather) {
    printf("\nSuggested Activities Based on the Weather:\n");
    printf("-------------------------------------------\n");

    for (int i = 0; i < DAYS; i++) {
        printf("Day %d Suggestion: ", weather[i].day);
        
        if (weather[i].temperature >= 30 && weather[i].humidity < 50) {
            printf("Perfect day for a picnic!\n");
        } else if (weather[i].humidity > 70 || strcmp(weather[i].condition, "Rainy") == 0) {
            printf("Take an umbrella and enjoy a cozy indoor day.\n");
        } else if (strcmp(weather[i].condition, "Cloudy") == 0) {
            printf("A nice day for a walk in the park.\n");
        } else if (weather[i].temperature < 0) {
            printf("Stay inside, it's freezing! Perfect for hot chocolate.\n");
        } else {
            printf("A versatile day, ideal for various activities.\n");
        }
    }
}

int main() {
    Weather weeklyWeather[DAYS];

    generateWeatherData(weeklyWeather);
    displayWeatherData(weeklyWeather);
    suggestActivities(weeklyWeather);

    return 0;
}