//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define weather types
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
} WeatherType;

// Structure to hold weather data
typedef struct {
    WeatherType type;
    int temperature; // in Celsius
} WeatherData;

// Function to get a random weather type
WeatherType getRandomWeatherType() {
    return rand() % 4; // Random number between 0 and 3
}

// Function to generate a random temperature based on weather type
int getTemperature(WeatherType weather) {
    switch (weather) {
        case SUNNY:
            return rand() % 15 + 20; // 20 to 34 for sunny
        case CLOUDY:
            return rand() % 10 + 15; // 15 to 24 for cloudy
        case RAINY:
            return rand() % 10 + 5;  // 5 to 14 for rainy
        case SNOWY:
            return rand() % 6 - 5;    // -5 to 0 for snowy
        default:
            return 0; // Fallback
    }
}

// Function to convert weather type to string
const char* weatherToString(WeatherType weather) {
    switch (weather) {
        case SUNNY: return "Sunny";
        case CLOUDY: return "Cloudy";
        case RAINY: return "Rainy";
        case SNOWY: return "Snowy";
        default: return "Unknown weather";
    }
}

// Function to print weather data for a specific day
void printWeather(int day, WeatherData weather) {
    printf("Day %d: Weather - %s, Temperature - %d°C\n", 
           day + 1, weatherToString(weather.type), weather.temperature);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    WeatherData weekWeather[7]; // Array to hold weather data for a week

    // Simulate the weather for a week
    for (int i = 0; i < 7; i++) {
        weekWeather[i].type = getRandomWeatherType();
        weekWeather[i].temperature = getTemperature(weekWeather[i].type);
    }

    // Display the weather data
    printf("Weather forecast for the week:\n");
    printf("=====================================\n");
    for (int i = 0; i < 7; i++) {
        printWeather(i, weekWeather[i]);
    }

    // Brave prediction for the weekend
    printf("\nWeekend Prediction:\n");
    for (int i = 5; i < 7; i++) { // Saturday and Sunday
        if (weekWeather[i].type == RAINY || weekWeather[i].type == SNOWY) {
            printf("Brace yourselves! It might be challenging with %s and a temperature of %d°C!\n", 
                   weatherToString(weekWeather[i].type), weekWeather[i].temperature);
        } else {
            printf("Enjoy your weekend! The weather is expected to be %s at %d°C.\n", 
                   weatherToString(weekWeather[i].type), weekWeather[i].temperature);
        }
    }

    return 0;
}