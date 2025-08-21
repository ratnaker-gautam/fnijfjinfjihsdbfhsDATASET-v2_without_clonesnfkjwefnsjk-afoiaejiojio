//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to hold weather information
typedef struct {
    char weatherType[20];
    float temperature;  // in degrees Celsius
    int humidity;       // in percentage
} Weather;

// Function to generate random weather conditions
Weather generateWeather() {
    Weather w;
    const char *weatherTypes[] = {"Sunny", "Cloudy", "Rainy", "Stormy", "Snowy"};
    
    // Random weather type from the array
    int typeIndex = rand() % 5;
    strcpy(w.weatherType, weatherTypes[typeIndex]);

    // Random temperature between -10 and 35
    w.temperature = (rand() % 461 - 100) / 10.0; // from -10.0 to 35.0
    // Random humidity between 0 and 100
    w.humidity = rand() % 101;                   // from 0% to 100%

    return w;
}

// Function to display weather information
void displayWeather(Weather w) {
    printf("Weather Type: %s\n", w.weatherType);
    printf("Temperature: %.1f °C\n", w.temperature);
    printf("Humidity: %d%%\n", w.humidity);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    Weather currentWeather = generateWeather();
    
    printf("=== Current Weather ===\n");
    displayWeather(currentWeather);

    // Show forecast for the next 5 days
    printf("\n=== 5-Day Weather Forecast ===\n");
    for (int i = 1; i <= 5; i++) {
        printf("Day %d:\n", i);
        Weather forecastWeather = generateWeather();
        displayWeather(forecastWeather);
        printf("\n");
    }

    // Additional features:
    printf("=== Weather Advice ===\n");
    if (currentWeather.humidity > 80) {
        printf("Advice: Carry an umbrella, it might rain!\n");
    } else if (currentWeather.humidity < 30) {
        printf("Advice: Stay hydrated, it's quite dry out!\n");
    } else if (currentWeather.temperature > 30) {
        printf("Advice: Wear light clothing, it's hot!\n");
    } else if (currentWeather.temperature < 0) {
        printf("Advice: Bundle up, it's freezing outside!\n");
    } else {
        printf("Advice: Enjoy the pleasant weather!\n");
    }

    return 0;
}