//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7
#define CITIES 5

typedef struct {
    char name[20];
    float temperature;   // in Celsius
    float humidity;      // as a percentage
    float windSpeed;     // in km/h
    char condition[20];  // e.g., clear, cloudy, rain
} Weather;

void generateWeather(Weather *weatherData) {
    const char *cityNames[CITIES] = {
        "New York", "Los Angeles", "Chicago", "Houston", "Phoenix"
    };

    const char *conditions[] = {
        "Clear", "Cloudy", "Rain", "Thunderstorm", "Snow"
    };

    for (int i = 0; i < CITIES; i++) {
        // Initialize city name
        snprintf(weatherData[i].name, sizeof(weatherData[i].name), "%s", cityNames[i]);
        
        // Generate temperature between -10 and 35 degrees Celsius
        weatherData[i].temperature = (rand() % 461 - 100) / 10.0;

        // Generate humidity between 20 and 100 percent
        weatherData[i].humidity = rand() % 81 + 20;

        // Generate wind speed between 0 and 100 km/h
        weatherData[i].windSpeed = rand() % 101;

        // Randomly select a weather condition
        snprintf(weatherData[i].condition, sizeof(weatherData[i].condition), "%s", 
                 conditions[rand() % (sizeof(conditions) / sizeof(conditions[0]))]);
    }
}

void displayWeather(const Weather *weatherData) {
    printf("%-15s %-10s %-8s %-10s %-15s\n", "City", "Temp(C)", "Humidity", "Wind(km/h)", "Condition");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < CITIES; i++) {
        printf("%-15s %-10.1f %-8.1f %-10.1f %-15s\n", weatherData[i].name, 
               weatherData[i].temperature, weatherData[i].humidity, 
               weatherData[i].windSpeed, weatherData[i].condition);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Weather weatherData[CITIES];

    for (int day = 1; day <= DAYS; day++) {
        printf("\nWeather Forecast for Day %d:\n", day);
        generateWeather(weatherData);
        displayWeather(weatherData);
    }

    return 0;
}