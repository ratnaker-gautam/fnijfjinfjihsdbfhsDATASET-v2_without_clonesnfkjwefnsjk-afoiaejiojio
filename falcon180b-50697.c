//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 365

// Define a structure for each city
typedef struct {
    char name[50];
    int temperature;
    int humidity;
} City;

// Define a structure for weather data
typedef struct {
    int day;
    City cities[MAX_CITIES];
} WeatherData;

// Function to initialize weather data
void initWeatherData(WeatherData* weatherData) {
    for (int i = 0; i < MAX_CITIES; i++) {
        weatherData->cities[i].temperature = rand() % 100;
        weatherData->cities[i].humidity = rand() % 100;
    }
}

// Function to print weather data
void printWeatherData(WeatherData* weatherData) {
    for (int i = 0; i < MAX_CITIES; i++) {
        printf("City: %s\n", weatherData->cities[i].name);
        printf("Temperature: %d\n", weatherData->cities[i].temperature);
        printf("Humidity: %d\n\n", weatherData->cities[i].humidity);
    }
}

// Function to simulate weather changes
void simulateWeather(WeatherData* weatherData, int days) {
    for (int i = 0; i < days; i++) {
        for (int j = 0; j < MAX_CITIES; j++) {
            weatherData->cities[j].temperature += rand() % 10 - 5;
            weatherData->cities[j].humidity += rand() % 10 - 5;
        }
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Define weather data
    WeatherData weatherData;
    initWeatherData(&weatherData);

    // Simulate weather changes for 365 days
    simulateWeather(&weatherData, MAX_DAYS);

    // Print initial weather data
    printf("Initial weather data:\n");
    printWeatherData(&weatherData);

    // Simulate weather changes for another 365 days
    simulateWeather(&weatherData, MAX_DAYS);

    // Print final weather data
    printf("\nFinal weather data:\n");
    printWeatherData(&weatherData);

    return 0;
}