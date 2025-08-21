//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DAYS 7
#define WEATHER_TYPES 5

const char *weather_types[WEATHER_TYPES] = {
    "Sunny",
    "Cloudy",
    "Rainy",
    "Snowy",
    "Stormy"
};

typedef struct {
    int day;
    char weather[10];
    int temperature;
} Weather;

void generate_weather_forecast(Weather forecast[], int days) {
    srand(time(NULL)); // Seed random number generator

    for (int i = 0; i < days; i++) {
        forecast[i].day = i + 1; // Day 1 to Day 7
        // Pick a random weather type
        strcpy(forecast[i].weather, weather_types[rand() % WEATHER_TYPES]);
        // Generate a random temperature between -10 and 35
        forecast[i].temperature = (rand() % 46) - 10; // Range: -10 to 35
    }
}

void display_forecast(Weather forecast[], int days) {
    printf("The upcoming week's weather forecast is as follows:\n");
    
    for (int i = 0; i < days; i++) {
        printf("Day %d: %s, Temperature: %d°C\n", 
               forecast[i].day, forecast[i].weather, forecast[i].temperature);
    }
}

void simulate_weather_behavior(Weather forecast[], int days) {
    printf("\nSurprising Weather Behaviors!\n");
    printf("-----------------------------------\n");

    for (int i = 0; i < days; i++) {
        printf("On day %d: ", forecast[i].day);

        if (strcmp(forecast[i].weather, "Sunny") == 0) {
            printf("Oh wow! It's so bright! Don't forget your sunglasses!\n");
        } 
        else if (strcmp(forecast[i].weather, "Cloudy") == 0) {
            printf("Hmm... It seems a bit gloomy. Perfect day for a cozy book!\n");
        } 
        else if (strcmp(forecast[i].weather, "Rainy") == 0) {
            printf("Rain, rain! Time to jump into some puddles or grab an umbrella!\n");
        } 
        else if (strcmp(forecast[i].weather, "Snowy") == 0) {
            printf("Snowflakes! Get your mittens on and prepare for a snowball fight!\n");
        } 
        else if (strcmp(forecast[i].weather, "Stormy") == 0) {
            printf("Yaiks! It's stormy! Maybe grab some popcorn and watch a movie indoors!\n");
        }
    }
}

int main() {
    Weather weekly_forecast[DAYS];

    generate_weather_forecast(weekly_forecast, DAYS);
    display_forecast(weekly_forecast, DAYS);
    simulate_weather_behavior(weekly_forecast, DAYS);

    return 0;
}