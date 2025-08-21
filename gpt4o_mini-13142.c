//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: unmistakable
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
    int temperature;
    int humidity;
    char weatherCondition[20];
} Weather;

const char* weatherConditions[] = {
    "Sunny", "Rainy", "Cloudy", "Stormy", "Windy", "Snowy"
};

void generateWeather(Weather* forecast, int day) {
    forecast[day].day = day + 1; // Day of the month
    forecast[day].temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    forecast[day].humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1);
    snprintf(forecast[day].weatherCondition, sizeof(forecast[day].weatherCondition), "%s", 
             weatherConditions[rand() % (sizeof(weatherConditions) / sizeof(weatherConditions[0]))]);
}

void printWeatherForecast(Weather* forecast) {
    printf("Weather Forecast for the Month:\n");
    printf("Day\tTemperature (°C)\tHumidity (%%)\tCondition\n");
    printf("-----------------------------------------------------\n");
    
    for (int i = 0; i < DAYS; i++) {
        printf("%d\t%d\t\t\t%d\t\t%s\n", 
               forecast[i].day, 
               forecast[i].temperature, 
               forecast[i].humidity, 
               forecast[i].weatherCondition);
    }
}

void suggestClothing(int temperature, const char* condition) {
    printf("Suggestion: ");
    if(temperature < 0) {
        printf("Wear a warm coat and boots. ");
    } else if(temperature <= 15) {
        printf("A jacket might be necessary. ");
    } else if(temperature <= 25) {
        printf("A light shirt or t-shirt should be fine. ");
    } else {
        printf("Stay cool in shorts and a t-shirt. ");
    }
    
    if(strcmp(condition, "Rainy") == 0 || strcmp(condition, "Stormy") == 0) {
        printf("Don't forget an umbrella! ");
    } else if(strcmp(condition, "Snowy") == 0) {
        printf("Be careful with the snow, and wear warm, waterproof gear! ");
    } else if(strcmp(condition, "Windy") == 0) {
        printf("A windbreaker can be helpful! ");
    }

    printf("\n");
}

int main() {
    srand(time(NULL));
    Weather forecast[DAYS];

    for (int i = 0; i < DAYS; i++) {
        generateWeather(forecast, i);
    }

    printWeatherForecast(forecast);

    printf("\nClothing Suggestions:\n");
    for (int i = 0; i < DAYS; i++) {
        printf("Day %d: ", forecast[i].day);
        suggestClothing(forecast[i].temperature, forecast[i].weatherCondition);
    }

    return 0;
}