//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_TO_SIMULATE 30
#define MIN_TEMP -10
#define MAX_TEMP 35
#define PROB_SUNNY 50  // as a percentage
#define PROB_CLOUDY 30 // as a percentage
#define PROB_RAINY 20  // as a percentage

typedef enum { SUNNY, CLOUDY, RAINY } WeatherType;

typedef struct {
    int day;
    WeatherType weather;
    int temperature;
} WeatherDay;

void generateWeather(WeatherDay *day) {
    int weatherProbability = rand() % 100;
    
    if (weatherProbability < PROB_SUNNY) {
        day->weather = SUNNY;
    } else if (weatherProbability < PROB_SUNNY + PROB_CLOUDY) {
        day->weather = CLOUDY;
    } else {
        day->weather = RAINY;
    }
    
    day->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
}

const char* weatherToString(WeatherType weather) {
    switch (weather) {
        case SUNNY:  return "Sunny";
        case CLOUDY: return "Cloudy";
        case RAINY:  return "Rainy";
        default:     return "Unknown";
    }
}

void printWeatherSummary(WeatherDay *days, int size) {
    printf("Weather Summary for the Month:\n");
    printf("Day  Weather   Temperature (°C)\n");
    printf("---------------------------------\n");
    
    for (int i = 0; i < size; i++) {
        printf("%-4d %-8s %-20d\n", days[i].day, weatherToString(days[i].weather), days[i].temperature);
    }
    printf("---------------------------------\n");
}

int main() {
    srand(time(NULL));
    
    WeatherDay weatherForecast[DAYS_TO_SIMULATE];
    
    for (int i = 0; i < DAYS_TO_SIMULATE; i++) {
        weatherForecast[i].day = i + 1;
        generateWeather(&weatherForecast[i]);
    }
    
    printWeatherSummary(weatherForecast, DAYS_TO_SIMULATE);
    
    int sunnyDays = 0, cloudyDays = 0, rainyDays = 0;
    for (int i = 0; i < DAYS_TO_SIMULATE; i++) {
        if (weatherForecast[i].weather == SUNNY) sunnyDays++;
        else if (weatherForecast[i].weather == CLOUDY) cloudyDays++;
        else rainyDays++;
    }
    
    printf("Summary Statistics:\n");
    printf("Sunny Days: %d\n", sunnyDays);
    printf("Cloudy Days: %d\n", cloudyDays);
    printf("Rainy Days: %d\n", rainyDays);
    
    return 0;
}