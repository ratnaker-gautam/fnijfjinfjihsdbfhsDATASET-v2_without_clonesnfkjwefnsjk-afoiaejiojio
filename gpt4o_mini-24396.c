//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define MAX_TEMP 40
#define MIN_TEMP -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 100
#define MIN_WIND_SPEED 0

typedef struct {
    char* day;
    int temperature;
    int humidity;
    int windSpeed;
} Weather;

void generateWeather(Weather* weather, const char* days[], int count) {
    srand(time(NULL)); // Seed random number generator
    for (int i = 0; i < count; i++) {
        weather[i].day = days[i];
        weather[i].temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;  // Random temp
        weather[i].humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY; // Random humidity
        weather[i].windSpeed = (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) + MIN_WIND_SPEED; // Random wind speed
    }
}

void displayWeather(const Weather* weather, int count) {
    printf("Weather Forecast for the Week:\n");
    printf("---------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-10s\n", "Day", "Temp (°C)", "Humidity (%)", "Wind (km/h)");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10s %-10d %-10d %-10d\n", weather[i].day, weather[i].temperature, weather[i].humidity, weather[i].windSpeed);
    }
    printf("---------------------------------------------------\n");
}

void freeWeatherData(Weather* weather) {
    free(weather);
}

int main() {
    const char* days[DAYS] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    Weather* weather = malloc(DAYS * sizeof(Weather));
    
    if (weather == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    
    generateWeather(weather, days, DAYS);
    displayWeather(weather, DAYS);
    
    freeWeatherData(weather);
    return 0;
}