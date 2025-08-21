//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define STORMY 3

const char *weather_types[] = {"Sunny", "Cloudy", "Rainy", "Stormy"};

typedef struct {
    int day;
    int weather; // Type of weather (0: Sunny, 1: Cloudy, 2: Rainy, 3: Stormy)
    float temperature; // Temperature in Celsius
    float humidity;    // Humidity in percentage
    float wind_speed;  // Wind speed in km/h
} Weather;

void simulate_weather(Weather *w) {
    // Simulating random weather conditions
    w->weather = rand() % 4; // Randomly choose weather type
    w->temperature = (rand() % 41) - 10; // Random temperature from -10 to 30
    w->humidity = rand() % 101; // Random humidity from 0 to 100%
    w->wind_speed = (rand() % 101) / 1.5; // Random wind speed from 0 to 66.67 km/h
}

void print_weather_report(Weather *w) {
    printf("Day %2d | Weather: %-7s | Temp: %+5.1f°C | Humidity: %3.1f%% | Wind Speed: %4.1f km/h\n",
           w->day, weather_types[w->weather], w->temperature, w->humidity, w->wind_speed);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Weather forecast[MAX_DAYS];

    // Simulating weather for the next MAX_DAYS days
    for (int day = 0; day < MAX_DAYS; day++) {
        forecast[day].day = day + 1; // Days are 1-indexed
        simulate_weather(&forecast[day]);
    }
    
    // Print the weather report
    printf("===== Weather Forecast =====\n");
    printf("Day   Weather   Temperature   Humidity   Wind Speed\n");
    printf("-----------------------------------------------------\n");
    for (int day = 0; day < MAX_DAYS; day++) {
        print_weather_report(&forecast[day]);
    }

    // Summary of Weather Conditions
    int sunny_days = 0, cloudy_days = 0, rainy_days = 0, stormy_days = 0;

    for (int day = 0; day < MAX_DAYS; day++) {
        switch (forecast[day].weather) {
            case SUNNY: sunny_days++; break;
            case CLOUDY: cloudy_days++; break;
            case RAINY: rainy_days++; break;
            case STORMY: stormy_days++; break;
        }
    }

    printf("\n===== Summary =====\n");
    printf("Sunny Days:  %d\n", sunny_days);
    printf("Cloudy Days: %d\n", cloudy_days);
    printf("Rainy Days:  %d\n", rainy_days);
    printf("Stormy Days: %d\n", stormy_days);
    
    return 0;
}