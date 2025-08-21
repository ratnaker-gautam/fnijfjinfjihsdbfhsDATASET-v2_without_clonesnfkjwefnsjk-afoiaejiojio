//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define DAYS 30
#define WEATHER_TYPES 5

// Define weather status codes
typedef enum {
    SUNNY,
    RAINY,
    CLOUDY,
    SNOWY,
    WINDY
} WeatherType;

// Function to get a random weather type
WeatherType get_random_weather() {
    return rand() % WEATHER_TYPES;
}

// Function to display weather information
void display_weather(int day, WeatherType weather) {
    const char* weather_descriptions[] = {
        "Sunny",
        "Rainy",
        "Cloudy",
        "Snowy",
        "Windy"
    };
    
    printf("Day %2d: %s\n", day + 1, weather_descriptions[weather]);
}

// Function to simulate the weather for a number of days
void simulate_weather(int num_days) {
    for (int day = 0; day < num_days; day++) {
        WeatherType weather = get_random_weather();
        display_weather(day, weather);
        sleep(1); // Simulate time passing
    }
}

// Function to generate a forecast for the month
void generate_monthly_forecast() {
    printf("Weather Forecast for the month:\n\n");
    
    // Simulate the weather for the entire month
    simulate_weather(DAYS);
}

int main() {
    // Seed the random number generator
    srand(time(0));

    printf("Welcome to the Weather Simulation Program!\n");
    printf("This program will simulate and display the weather for the next 30 days.\n");
    
    generate_monthly_forecast();
    
    printf("\nThank you for using the Weather Simulation Program. Goodbye!\n");
    return 0;
}