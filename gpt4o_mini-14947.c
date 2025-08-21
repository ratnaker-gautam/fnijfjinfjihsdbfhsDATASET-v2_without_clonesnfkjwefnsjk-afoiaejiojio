//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define CITY_NAME "Neon Haven"
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_TEMPERATURE 50
#define MIN_TEMPERATURE -20
#define NUM_DAYS 7
#define NUM_HOURS 24

typedef struct {
    int temperature;  // in Celsius
    int humidity;     // in percentage
    char weather[30]; // e.g. "Rain", "Clear", "Fog"
} Weather;

void generateWeather(Weather *w) {
    w->temperature = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE; 
    w->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;

    if (w->humidity > 80) {
        snprintf(w->weather, sizeof(w->weather), "Rain");
    } else if (w->humidity < 20) {
        snprintf(w->weather, sizeof(w->weather), "Clear");
    } else if (w->humidity <= 80 && w->humidity >= 60) {
        snprintf(w->weather, sizeof(w->weather), "Fog");
    } else {
        snprintf(w->weather, sizeof(w->weather), "Overcast");
    }
}

void printWeather(const Weather *w, int hour) {
    const char *day_part;

    if(hour < 6) day_part = "Night";
    else if(hour < 12) day_part = "Morning";
    else if(hour < 18) day_part = "Afternoon";
    else day_part = "Evening";

    printf("[ %s - %s ] Temperature: %d°C, Humidity: %d%%, Weather: %s\n",
           CITY_NAME, day_part, w->temperature, w->humidity, w->weather);
}

void printForecast(Weather forecast[NUM_DAYS][NUM_HOURS]) {
    printf("Weather Forecast for %s:\n", CITY_NAME);
    for (int day = 0; day < NUM_DAYS; day++) {
        printf("Day %d:\n", day + 1);
        for (int hour = 0; hour < NUM_HOURS; hour++) {
            printWeather(&forecast[day][hour], hour);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Weather forecast[NUM_DAYS][NUM_HOURS];

    // Generate forecast for the upcoming days
    for (int day = 0; day < NUM_DAYS; day++) {
        for (int hour = 0; hour < NUM_HOURS; hour++) {
            generateWeather(&forecast[day][hour]);
            usleep(10000); // Simulate time delay between weather generations
        }
    }

    // Print the weather forecast
    printForecast(forecast);

    // Additional cyberpunk visuals 
    printf("🚀 Welcome to the Cyberpunk Future of Weather Prediction! 🌌\n");
    printf("Expect the unexpected! Stay tuned to your neon screens for further updates.\n");
    
    return 0;
}