//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define SUNNY 0
#define RAINY 1
#define SNOWY 2
#define CLOUDY 3

// Function Prototypes
void generateWeather(int weather[DAYS]);
void displayWeather(int weather[DAYS]);
const char* getWeatherCondition(int condition);
const char* getEmotion(int condition);

int main() {
    int weather[DAYS];
    
    // Seed the random number generator
    srand(time(NULL));
    
    // Generate weather data
    generateWeather(weather);
    
    // Display the generated weather
    displayWeather(weather);
    
    return 0;
}

// Function to generate random weather for a specified number of days
void generateWeather(int weather[DAYS]) {
    for (int i = 0; i < DAYS; i++) {
        weather[i] = rand() % 4; // Random number between 0 and 3
    }
}

// Function to display the weather for each day
void displayWeather(int weather[DAYS]) {
    printf("Weather Simulation for the Next %d Days:\n", DAYS);
    printf("------------------------------------------\n");

    for (int i = 0; i < DAYS; i++) {
        printf("Day %d: %s - People feel %s\n", 
                i + 1, 
                getWeatherCondition(weather[i]), 
                getEmotion(weather[i]));
    }
}

// Function to return a string describing the weather condition
const char* getWeatherCondition(int condition) {
    switch (condition) {
        case SUNNY: return "Sunny";
        case RAINY: return "Rainy";
        case SNOWY: return "Snowy";
        case CLOUDY: return "Cloudy";
        default: return "Unknown";
    }
}

// Function to return a string describing the general emotion based on the weather
const char* getEmotion(int condition) {
    switch (condition) {
        case SUNNY: return "cheerful";
        case RAINY: return "melancholic";
        case SNOWY: return "nostalgic";
        case CLOUDY: return "thoughtful";
        default: return "neutral";
    }
}