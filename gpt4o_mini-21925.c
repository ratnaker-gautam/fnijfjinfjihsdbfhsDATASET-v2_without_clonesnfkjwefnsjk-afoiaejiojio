//GPT-4o-mini DATASET v1.0 Category: Weather simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CITIES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float temperature; // in Celsius
    float humidity;    // in percentage
    float windSpeed;   // in km/h
    char condition[20]; // e.g. Clear, Rainy, Snowy
} WeatherData;

void generateRandomWeather(WeatherData *data) {
    // Generate random weather conditions
    data->temperature = ((float)(rand() % 401) - 200) / 2; // Random temperature between -200 to 200°C
    data->humidity = (float)(rand() % 101); // Random humidity between 0 to 100%
    data->windSpeed = (float)(rand() % 101); // Random wind speed between 0 to 100 km/h

    // Random weather conditions
    const char *conditions[] = {"Clear", "Cloudy", "Rainy", "Snowy", "Stormy", "Foggy"};
    strcpy(data->condition, conditions[rand() % 6]);
}

void displayWeather(const WeatherData *data) {
    printf("City: %s\n", data->name);
    printf("Temperature: %.2f °C\n", data->temperature);
    printf("Humidity: %.2f%%\n", data->humidity);
    printf("Wind Speed: %.2f km/h\n", data->windSpeed);
    printf("Condition: %s\n", data->condition);
    printf("--------------------------------\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    WeatherData cities[MAX_CITIES];

    // Define some city names
    const char *cityNames[] = {
        "New York", "Los Angeles", "Chicago", "Houston", 
        "Phoenix", "Philadelphia", "San Antonio", "San Diego", 
        "Dallas", "San Jose"
    };

    // Initialize weather data for each city
    for (int i = 0; i < MAX_CITIES; i++) {
        strncpy(cities[i].name, cityNames[i], MAX_NAME_LENGTH);
        generateRandomWeather(&cities[i]);
    }

    // Display the weather data
    printf("Weather Simulation Report:\n");
    printf("===========================\n");
    for (int i = 0; i < MAX_CITIES; i++) {
        displayWeather(&cities[i]);
    }

    // Write the weather data to a file
    FILE *file = fopen("weather_report.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for writing\n");
        return 1;
    }

    fprintf(file, "Weather Simulation Report:\n");
    fprintf(file, "===========================\n");
    for (int i = 0; i < MAX_CITIES; i++) {
        fprintf(file, "City: %s\n", cities[i].name);
        fprintf(file, "Temperature: %.2f °C\n", cities[i].temperature);
        fprintf(file, "Humidity: %.2f%%\n", cities[i].humidity);
        fprintf(file, "Wind Speed: %.2f km/h\n", cities[i].windSpeed);
        fprintf(file, "Condition: %s\n", cities[i].condition);
        fprintf(file, "--------------------------------\n");
    }
    
    fclose(file);
    printf("Weather report saved to weather_report.txt\n");

    return 0;
}