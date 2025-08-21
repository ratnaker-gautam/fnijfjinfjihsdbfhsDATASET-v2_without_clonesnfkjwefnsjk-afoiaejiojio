//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_DAYS 30

// Define weather types
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY,
    STORMY
} WeatherType;

// Function to convert WeatherType to string
const char* weatherToString(WeatherType weather) {
    switch(weather) {
        case SUNNY: return "Sunny";
        case CLOUDY: return "Cloudy";
        case RAINY: return "Rainy";
        case SNOWY: return "Snowy";
        case STORMY: return "Stormy";
        default: return "Unknown";
    }
}

// Function to generate random weather for a day
WeatherType generateRandomWeather() {
    return rand() % 5;  // Randomly returns a number between 0 and 4
}

// Function to display the weather forecast
void displayForecast(WeatherType forecast[NUM_DAYS]) {
    printf("Weather Forecast for the Next %d Days:\n", NUM_DAYS);
    printf("-------------------------------------\n");
    
    for(int i = 0; i < NUM_DAYS; i++) {
        printf("Day %2d: %s\n", i + 1, weatherToString(forecast[i]));
    }
    printf("-------------------------------------\n");
}

// Function to count weather types
void countWeatherTypes(WeatherType forecast[NUM_DAYS]) {
    int weatherCount[5] = {0}; // Count for each weather type
    
    for(int i = 0; i < NUM_DAYS; i++) {
        weatherCount[forecast[i]]++;
    }

    printf("Weather Type Counts:\n");
    printf("---------------------\n");
    printf("Sunny:   %d\n", weatherCount[SUNNY]);
    printf("Cloudy:  %d\n", weatherCount[CLOUDY]);
    printf("Rainy:   %d\n", weatherCount[RAINY]);
    printf("Snowy:   %d\n", weatherCount[SNOWY]);
    printf("Stormy:  %d\n", weatherCount[STORMY]);
    printf("---------------------\n");
}

// Main function to simulate weather for 30 days
int main() {
    srand(time(NULL)); // Seed for random number generation
    
    WeatherType forecast[NUM_DAYS];
    
    // Generate random weather for each day
    for(int i = 0; i < NUM_DAYS; i++) {
        forecast[i] = generateRandomWeather();
    }

    // Display the forecast
    displayForecast(forecast);

    // Count and display the weather types
    countWeatherTypes(forecast);

    return 0;
}