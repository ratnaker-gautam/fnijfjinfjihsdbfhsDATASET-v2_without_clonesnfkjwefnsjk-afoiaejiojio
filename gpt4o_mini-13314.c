//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_DAYS 30
#define MAX_CITIES 5

typedef struct {
    char name[30];
    float temperature[MAX_DAYS];
    float humidity[MAX_DAYS];
    float windSpeed[MAX_DAYS];
} CityWeather;

void initializeWeatherData(CityWeather *cities, int numCities) {
    const char *cityNames[] = {"New York", "Los Angeles", "Chicago", "Miami", "Dallas"};
    
    for (int i = 0; i < numCities; i++) {
        strncpy(cities[i].name, cityNames[i], sizeof(cities[i].name));
        for (int j = 0; j < MAX_DAYS; j++) {
            cities[i].temperature[j] = (rand() % 61) - 30; // Random temp from -30 to 30
            cities[i].humidity[j] = (rand() % 101); // Random humidity from 0 to 100
            cities[i].windSpeed[j] = (rand() % 41); // Random wind speed from 0 to 40
        }
    }
}

void printWeatherData(const CityWeather *cities, int numCities) {
    printf("%-15s %-10s %-10s %-10s\n", "City", "Temp(°C)", "Humidity(%)", "Wind(m/s)");
    printf("--------------------------------------------------------\n");
    
    for (int i = 0; i < numCities; i++) {
        for (int j = 0; j < MAX_DAYS; j++) {
            printf("%-15s %-10.2f %-10.2f %-10.2f\n", cities[i].name, cities[i].temperature[j],
                   cities[i].humidity[j], cities[i].windSpeed[j]);
        }
    }
}

void getAverageWeatherData(const CityWeather *cities, int numCities) {
    printf("\nAverage Weather Data for the Last %d Days:\n", MAX_DAYS);
    printf("%-15s %-10s %-10s %-10s\n", "City", "Avg Temp(°C)", "Avg Humidity(%)", "Avg Wind(m/s)");
    printf("----------------------------------------------------------\n");
    
    for (int i = 0; i < numCities; i++) {
        float avgTemp = 0, avgHumidity = 0, avgWindSpeed = 0;
        for (int j = 0; j < MAX_DAYS; j++) {
            avgTemp += cities[i].temperature[j];
            avgHumidity += cities[i].humidity[j];
            avgWindSpeed += cities[i].windSpeed[j];
        }
        avgTemp /= MAX_DAYS;
        avgHumidity /= MAX_DAYS;
        avgWindSpeed /= MAX_DAYS;

        printf("%-15s %-10.2f %-10.2f %-10.2f\n", cities[i].name, avgTemp, avgHumidity, avgWindSpeed);
    }
}

void saveWeatherData(const CityWeather *cities, int numCities) {
    FILE *file = fopen("weather_data.txt", "w");
    if (!file) {
        printf("Error saving weather data.\n");
        return;
    }
    for (int i = 0; i < numCities; i++) {
        fprintf(file, "City: %s\n", cities[i].name);
        for (int j = 0; j < MAX_DAYS; j++) {
            fprintf(file, "Day %d - Temp: %.2f, Humidity: %.2f, Wind: %.2f\n", j + 1,
                   cities[i].temperature[j], cities[i].humidity[j], cities[i].windSpeed[j]);
        }
        fprintf(file, "\n");
    }
    fclose(file);
    printf("Weather data saved to weather_data.txt\n");
}

int main() {
    srand(time(0));
    
    CityWeather cities[MAX_CITIES];
    initializeWeatherData(cities, MAX_CITIES);
    
    printWeatherData(cities, MAX_CITIES);
    
    getAverageWeatherData(cities, MAX_CITIES);
    
    saveWeatherData(cities, MAX_CITIES);
    
    return 0;
}