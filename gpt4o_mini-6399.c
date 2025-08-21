//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS 7

const char *weather_types[] = {"Sunny", "Cloudy", "Rainy", "Thunderstorm", "Snowy"};

typedef struct {
    int day;
    float temperature;  // in Celsius
    float humidity;     // in percentage
    const char *weather_type;
} Weather;

void generateWeather(Weather *weatherForecast);
void displayReport(Weather *weatherForecast);
float calculateAverageTemperature(Weather *weatherForecast);
float calculateAverageHumidity(Weather *weatherForecast);

int main() {
    srand(time(NULL));  // Seed the random number generator

    Weather weatherForecast[DAYS];

    // Generate the weather forecast
    generateWeather(weatherForecast);

    // Display the weather report
    displayReport(weatherForecast);

    return 0;
}

void generateWeather(Weather *weatherForecast) {
    for (int i = 0; i < DAYS; i++) {
        weatherForecast[i].day = i + 1;
        weatherForecast[i].temperature = (rand() % 301 - 100) / 10.0; // Random temperature from -10.0 to 30.0
        weatherForecast[i].humidity = rand() % 101; // 0% to 100%
        weatherForecast[i].weather_type = weather_types[rand() % 5]; // Random weather type
    }
}

void displayReport(Weather *weatherForecast) {
    printf("Weather Report for the Next %d Days:\n", DAYS);
    printf("-------------------------------------------------\n");
    printf("%-5s %-15s %-15s %-15s\n", "Day", "Temperature (°C)", "Humidity (%)", "Weather Type");
    printf("-------------------------------------------------\n");
    
    for (int i = 0; i < DAYS; i++) {
        printf("%-5d %-15.1f %-15.1f %-15s\n", 
                weatherForecast[i].day, 
                weatherForecast[i].temperature, 
                weatherForecast[i].humidity, 
                weatherForecast[i].weather_type);
    }

    printf("-------------------------------------------------\n");
    printf("Average Temperature: %.1f °C\n", calculateAverageTemperature(weatherForecast));
    printf("Average Humidity: %.1f %%\n", calculateAverageHumidity(weatherForecast));
}

float calculateAverageTemperature(Weather *weatherForecast) {
    float totalTemperature = 0.0;
    for (int i = 0; i < DAYS; i++) {
        totalTemperature += weatherForecast[i].temperature;
    }
    return totalTemperature / DAYS;
}

float calculateAverageHumidity(Weather *weatherForecast) {
    float totalHumidity = 0.0;
    for (int i = 0; i < DAYS; i++) {
        totalHumidity += weatherForecast[i].humidity;
    }
    return totalHumidity / DAYS;
}