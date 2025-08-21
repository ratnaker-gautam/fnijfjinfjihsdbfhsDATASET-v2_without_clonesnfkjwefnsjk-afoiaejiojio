//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 30 // Number of days to simulate
#define WEATHER_TYPES 5 // Number of weather conditions

// Enum for weather types
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY,
    SNOWY
} WeatherType;

// Function to simulate weather conditions for given day
WeatherType simulate_weather() {
    return rand() % WEATHER_TYPES; // Randomly select a weather condition
}

// Function to get the string representation of the weather type
const char* weather_to_string(WeatherType weather) {
    switch (weather) {
        case SUNNY: return "Sunny";
        case CLOUDY: return "Cloudy";
        case RAINY: return "Rainy";
        case STORMY: return "Stormy";
        case SNOWY: return "Snowy";
        default: return "Unknown";
    }
}

// Function to analyze weather data
void analyze_weather(WeatherType weather_data[], int days) {
    int weather_count[WEATHER_TYPES] = {0};

    // Count occurrences of each weather type
    for (int i = 0; i < days; i++) {
        weather_count[weather_data[i]]++;
    }

    // Print analysis results
    printf("\nWeather Analysis for the Month:\n");
    for (int i = 0; i < WEATHER_TYPES; i++) {
        printf("%s: %d days (%.2f%%)\n", weather_to_string(i), 
               weather_count[i],
               (weather_count[i] / (float) days) * 100);
    }
}

// Main function to run the weather simulation
int main() {
    // Seed random number generator
    srand(time(NULL));

    // Create an array to hold weather data
    WeatherType weather_data[DAYS];

    // Simulate weather for each day
    printf("Weather Simulation for the Next 30 Days:\n");
    for (int i = 0; i < DAYS; i++) {
        weather_data[i] = simulate_weather(); // Get simulated weather
        printf("Day %2d: %s\n", i + 1, weather_to_string(weather_data[i]));
    }

    // Analyze the simulated weather data
    analyze_weather(weather_data, DAYS);

    return 0;
}