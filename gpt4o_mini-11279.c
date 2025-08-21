//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30
#define TEMP_MIN -30
#define TEMP_MAX 50
#define PRECIP_MIN 0
#define PRECIP_MAX 100
#define WIND_MIN 0
#define WIND_MAX 150

typedef struct {
    int day;
    int temperature;
    int precipitation;
    int windSpeed;
} Weather;

void generateWeather(Weather *weather) {
    // Seed the random number generator
    srand(time(0));

    // Generate weather data for 30 days
    for (int i = 0; i < DAYS; i++) {
        weather[i].day = i + 1;
        // Shocking, unpredictable temperature! 
        weather[i].temperature = (rand() % (TEMP_MAX - TEMP_MIN + 1)) + TEMP_MIN; 
        // Look out! Precipitation could drown us!
        weather[i].precipitation = (rand() % (PRECIP_MAX - PRECIP_MIN + 1)) + PRECIP_MIN;
        // Is that a tornado forming? 
        weather[i].windSpeed = (rand() % (WIND_MAX - WIND_MIN + 1)) + WIND_MIN;
    }
}

void displayWeather(Weather *weather) {
    printf("Weather Forecast for the Next 30 Days!\n");
    printf("Day\tTemperature (C)\tPrecipitation (mm)\tWind Speed (km/h)\n");
    printf("-----------------------------------------------------------\n");

    for (int i = 0; i < DAYS; i++) {
        printf("%d\t%d\t\t\t%d\t\t\t%d\n", 
               weather[i].day, 
               weather[i].temperature, 
               weather[i].precipitation, 
               weather[i].windSpeed);
    }
}

void analyzeWeather(Weather *weather) {
    int hotDays = 0, coldDays = 0, rainyDays = 0, windyDays = 0;
    
    for (int i = 0; i < DAYS; i++) {
        if (weather[i].temperature > 30) hotDays++;
        if (weather[i].temperature < 0) coldDays++;
        if (weather[i].precipitation > 50) rainyDays++;
        if (weather[i].windSpeed > 100) windyDays++;
    }

    printf("\n### Weather Analysis ###\n");
    printf("Hot Days (Temperature > 30C): %d\n", hotDays);
    printf("Cold Days (Temperature < 0C): %d\n", coldDays);
    printf("Rainy Days (Precipitation > 50mm): %d\n", rainyDays);
    printf("Windy Days (Wind Speed > 100km/h): %d\n", windyDays);
}

int main() {
    Weather weather[DAYS];

    generateWeather(weather);
    displayWeather(weather);
    analyzeWeather(weather);

    return 0;
}