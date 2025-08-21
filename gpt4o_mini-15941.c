//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7

typedef struct {
    char* type;
    float temperature; // in Celsius
    float humidity;    // in percentage
    float windSpeed;   // in km/h
} Weather;

void generateWeather(Weather* weather) {
    // Array of possible weather types
    char* weatherTypes[] = {"Sunny", "Cloudy", "Rainy", "Snowy", "Windy"};
    int randomWeatherType = rand() % 5;
    
    weather->type = weatherTypes[randomWeatherType];
    weather->temperature = (rand() % 41) - 10; // Temperature between -10 to 30 degrees Celsius
    weather->humidity = (rand() % 101);        // Humidity between 0 to 100%
    weather->windSpeed = (rand() % 101);       // Wind speed between 0 to 100 km/h
}

void printWeather(Weather weather, int day) {
    printf("Day %d:\n", day + 1);
    printf("  Weather: %s\n", weather.type);
    printf("  Temperature: %.1f°C\n", weather.temperature);
    printf("  Humidity: %.1f%%\n", weather.humidity);
    printf("  Wind Speed: %.1f km/h\n", weather.windSpeed);
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Weather weekWeather[DAYS_IN_WEEK];

    // Generate weather for each day of the week
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        generateWeather(&weekWeather[i]);
    }

    // Print the weather summary for the week
    printf("Weekly Weather Report:\n");
    printf("========================\n");

    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        printWeather(weekWeather[i], i);
    }

    printf("========================\n");
    printf("End of report.\n");

    return 0;
}