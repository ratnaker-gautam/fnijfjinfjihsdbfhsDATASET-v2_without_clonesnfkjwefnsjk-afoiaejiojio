//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 7
#define NUM_CITIES 3

// Enumeration for weather conditions
typedef enum {
    SUNNY,
    CLOUDY,
    RAINY,
    STORMY,
    SNOWY
} WeatherType;

// Structure to represent a day's weather for a city
typedef struct {
    char cityName[50];
    WeatherType weather;
    float temperature;
    float humidity;
} WeatherDay;

// Function to generate random weather conditions 
WeatherType generateRandomWeather() {
    return rand() % 5; // Returns a random WeatherType
}

// Function to simulate temperature based on weather 
float generateTemperature(WeatherType weather) {
    switch (weather) {
        case SUNNY: return (rand() % 10 + 20); // 20-29 degrees Celsius
        case CLOUDY: return (rand() % 10 + 15); // 15-24 degrees Celsius
        case RAINY: return (rand() % 10 + 10);  // 10-19 degrees Celsius
        case STORMY: return (rand() % 10 + 5);   // 5-14 degrees Celsius
        case SNOWY: return (rand() % 5 - 5);      // -5 to 0 degrees Celsius
        default: return 0; // Should never reach here
    }
}

// Function to generate random humidity based on weather
float generateHumidity(WeatherType weather) {
    switch (weather) {
        case SUNNY: return (rand() % 20 + 30); // 30-49%
        case CLOUDY: return (rand() % 20 + 40); // 40-59%
        case RAINY: return (rand() % 20 + 60); // 60-79%
        case STORMY: return (rand() % 20 + 70); // 70-89%
        case SNOWY: return (rand() % 30 + 50);  // 50-79%
        default: return 0; // Should never reach here
    }
}

// Function to create weather data for a city
void generateWeatherData(WeatherDay *weatherData, const char *cityName) {
    strcpy(weatherData->cityName, cityName);
    weatherData->weather = generateRandomWeather();
    weatherData->temperature = generateTemperature(weatherData->weather);
    weatherData->humidity = generateHumidity(weatherData->weather);
}

// Function to print weather data
void printWeatherData(WeatherDay *weatherData) {
    const char *weatherConditions[] = {"Sunny", "Cloudy", "Rainy", "Stormy", "Snowy"};
    printf("City: %s\n", weatherData->cityName);
    printf("Weather: %s\n", weatherConditions[weatherData->weather]);
    printf("Temperature: %.2f °C\n", weatherData->temperature);
    printf("Humidity: %.2f%%\n", weatherData->humidity);
    printf("\n");
}

// Main function to run the weather simulation
int main() {
    WeatherDay weatherData[NUM_CITIES][NUM_DAYS];
    const char *cities[NUM_CITIES] = {"New York", "Los Angeles", "Chicago"};

    // Seed the random number generator
    srand(time(NULL));

    // Generate weather data for the next 7 days in each city
    for (int i = 0; i < NUM_CITIES; i++) {
        for (int j = 0; j < NUM_DAYS; j++) {
            generateWeatherData(&weatherData[i][j], cities[i]);
        }
    }

    // Output the weather data for each city
    for (int i = 0; i < NUM_CITIES; i++) {
        printf("Weather forecast for %s:\n", cities[i]);
        for (int j = 0; j < NUM_DAYS; j++) {
            printf("Day %d:\n", j + 1);
            printWeatherData(&weatherData[i][j]);
        }
        printf("--------------------------------------------------\n");
    }

    return 0;
}