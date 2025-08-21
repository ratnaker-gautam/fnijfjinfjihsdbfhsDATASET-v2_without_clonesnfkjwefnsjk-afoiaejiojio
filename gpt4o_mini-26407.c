//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DAYS 7
#define LOCATION_SIZE 50

// Enums for weather type
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY,
    SNOWY,
    WEATHER_TYPE_COUNT // This will help in randomizing weather types
} WeatherType;

// Structure to hold daily weather information
typedef struct {
    char location[LOCATION_SIZE];
    int temperature; // in Celsius
    int humidity;    // in percentage
    WeatherType type;
} DailyWeather;

// Function to get weather type as a string
const char *getWeatherTypeString(WeatherType type) {
    switch (type) {
        case SUNNY: return "Sunny";
        case CLOUDY: return "Cloudy";
        case RAINY: return "Rainy";
        case STORMY: return "Stormy";
        case SNOWY: return "Snowy";
        default: return "Unknown";
    }
}

// Function to generate random weather data for a day
DailyWeather generateDailyWeather(const char *location) {
    DailyWeather weather;
    
    strncpy(weather.location, location, LOCATION_SIZE);
    
    // Random temperature between -10 and 40 degrees Celsius
    weather.temperature = (rand() % 51) - 10;
    
    // Random humidity between 20 and 100 percent
    weather.humidity = (rand() % 81) + 20;
    
    // Random weather type
    weather.type = (WeatherType)(rand() % WEATHER_TYPE_COUNT);
    
    return weather;
}

// Function to print weather data for a week
void printWeeklyWeather(const DailyWeather weekWeather[DAYS]) {
    printf("\n--- Weekly Weather Summary ---\n\n");
    for (int i = 0; i < DAYS; i++) {
        printf("Day %d in %s:\n", i + 1, weekWeather[i].location);
        printf("  Temperature: %d°C\n", weekWeather[i].temperature);
        printf("  Humidity: %d%%\n", weekWeather[i].humidity);
        printf("  Weather: %s\n\n", getWeatherTypeString(weekWeather[i].type));
    }
}

int main() {
    // Seed for random number generation
    srand(time(0));
    
    char location[LOCATION_SIZE];
    DailyWeather weekWeather[DAYS];

    printf("Welcome to the Awesome Weather Simulation!\n");
    printf("Please enter the location you want to simulate: ");
    fgets(location, LOCATION_SIZE, stdin);
    location[strcspn(location, "\n")] = '\0'; // Remove newline character

    // Generate and store weather data for each day
    for (int i = 0; i < DAYS; i++) {
        weekWeather[i] = generateDailyWeather(location);
    }

    // Print the weekly weather summary
    printWeeklyWeather(weekWeather);

    printf("Thank you for using the Awesome Weather Simulation. Have a great day!\n");

    return 0;
}