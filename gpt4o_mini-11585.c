//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants for weather conditions
#define SUNNY 0
#define RAINY 1
#define CLOUDY 2
#define WINDY 3
#define STORMY 4

// Structure to represent weather data
typedef struct {
    int condition;
    float temperature; // in Celsius
    float humidity;    // in percentage
} Weather;

// Function to generate random weather
Weather generateWeather() {
    Weather w;
    
    w.condition = rand() % 5; // Randomly choose a weather condition
    w.temperature = (rand() % 401 - 200) / 10.0; // Random temp between -20 to 20 degrees
    w.humidity = rand() % 101; // Random humidity from 0% to 100%

    return w;
}

// Function to get a string representation of the weather condition
const char* getConditionString(int condition) {
    switch(condition) {
        case SUNNY: return "Sunny";
        case RAINY: return "Rainy";
        case CLOUDY: return "Cloudy";
        case WINDY:  return "Windy";
        case STORMY: return "Stormy";
        default:     return "Unknown";
    }
}

// Function to display weather information
void displayWeather(Weather w) {
    printf("Current Weather Condition: %s\n", getConditionString(w.condition));
    printf("Temperature: %.1f °C\n", w.temperature);
    printf("Humidity: %.1f %%\n", w.humidity);
    printf("------------------------------------------------\n");
}

// Function to simulate a weather report for a week
void simulateWeatherWeek() {
    printf("\n***** Weekly Weather Simulation *****\n");
    for(int day = 1; day <= 7; day++) {
        printf("Day %d:\n", day);
        Weather currentWeather = generateWeather();
        displayWeather(currentWeather);
    }
    printf("******************************************\n");
}

// Function to run the weather simulation
void runWeatherSimulation() {
    srand(time(NULL)); // Seed the random number generator
    printf("Welcome to the Weather Simulation Program!\n");
    printf("Get ready for a wild and energetic weather report!\n");
    printf("Press ENTER to see the week’s weather forecast:\n");
    
    getchar(); // Wait for the user to press ENTER
    
    simulateWeatherWeek();
    
    printf("Thank you for participating in our weather simulation!\n");
}

// Main function
int main() {
    runWeatherSimulation();
    return 0;
}