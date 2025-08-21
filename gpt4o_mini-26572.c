//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WEATHER_RECORDS 10

// Structure to hold weather data
typedef struct {
    float temperature; // in Celsius
    float humidity;    // in percentage
    float windSpeed;   // in km/h
} Weather;

// Function declarations
void generateWeather(Weather *weather);
void displayWeather(const Weather *weather);
void simulateWeather(Weather weatherRecords[], int count);

int main() {
    // Seed random number generator
    srand(time(NULL));

    Weather weatherRecords[MAX_WEATHER_RECORDS];
    simulateWeather(weatherRecords, MAX_WEATHER_RECORDS);
    
    printf("Weather Simulation\n");
    printf("===================\n");
    for(int i = 0; i < MAX_WEATHER_RECORDS; i++) {
        printf("Record %d:\n", i + 1);
        displayWeather(&weatherRecords[i]);
        printf("-------------------\n");
    }
    
    return 0;
}

// Generate random weather data
void generateWeather(Weather *weather) {
    weather->temperature = (float)(rand() % 41) - 10; // Temperature from -10 to 30
    weather->humidity = (float)(rand() % 101);         // Humidity from 0% to 100%
    weather->windSpeed = (float)(rand() % 121);         // Wind speed from 0 to 120 km/h
}

// Display weather data
void displayWeather(const Weather *weather) {
    printf("Temperature: %.2f °C\n", weather->temperature);
    printf("Humidity: %.2f %%\n", weather->humidity);
    printf("Wind Speed: %.2f km/h\n", weather->windSpeed);
}

// Simulate a series of weather conditions
void simulateWeather(Weather weatherRecords[], int count) {
    for(int i = 0; i < count; i++) {
        generateWeather(&weatherRecords[i]);
    }
}