//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define DAYS 30
#define TIME_INTERVAL 1 // in seconds

typedef enum { Sunny, Rainy, Cloudy, Snowy } WeatherType;

typedef struct {
    int day;
    WeatherType weather;
    int temperature; // in degrees Celsius
    int humidity;    // in percentage
} Weather;

void generateWeather(Weather *w) {
    // Randomly generates weather data
    w->temperature = rand() % 41 - 10; // Temperature between -10 and 30
    w->humidity = rand() % 101; // Humidity between 0 and 100
    int weatherCondition = rand() % 4;
    w->weather = (WeatherType)weatherCondition;
}

void displayWeather(const Weather *w) {
    printf("Day %2d: ", w->day);
    
    switch (w->weather) {
        case Sunny:
            printf("Sunny  ");
            break;
        case Rainy:
            printf("Rainy  ");
            break;
        case Cloudy:
            printf("Cloudy ");
            break;
        case Snowy:
            printf("Snowy  ");
            break;
    }

    printf("Temperature: %3d°C  Humidity: %3d%%\n", w->temperature, w->humidity);
}

int main() {
    srand(time(NULL)); // Seed random number generator
    
    Weather weekForecast[DAYS];
    
    // Generate weather for each day
    for (int i = 0; i < DAYS; i++) {
        weekForecast[i].day = i + 1;
        generateWeather(&weekForecast[i]);
    }
    
    // Simulation loop for the weather
    for (int i = 0; i < DAYS; i++) {
        // Display current weather
        displayWeather(&weekForecast[i]);
        
        // Wait for TIME_INTERVAL seconds before showing the next day's weather
        sleep(TIME_INTERVAL);
    }
    
    // End of the simulation
    printf("Weather simulation for the month completed. Enjoy your day!\n");
    
    return 0;
}