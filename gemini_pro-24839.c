//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A structure to represent a location
typedef struct {
    char name[32];
    double latitude;
    double longitude;
    double temperature;
    double humidity;
    double windSpeed;
} Location;

// A structure to represent a weather forecast
typedef struct {
    Location location;
    char date[11];
    char time[6];
    char forecast[256];
} Forecast;

// A function to generate a random location
Location generateRandomLocation() {
    Location location;
    
    // Generate a random name
    char name[32];
    for (int i = 0; i < 32; i++) {
        name[i] = (rand() % 26) + 'a';
    }
    name[31] = '\0';
    strcpy(location.name, name);
    
    // Generate a random latitude
    location.latitude = (rand() % 180) - 90;
    
    // Generate a random longitude
    location.longitude = (rand() % 360) - 180;
    
    // Generate a random temperature
    location.temperature = (rand() % 50) - 25;
    
    // Generate a random humidity
    location.humidity = (rand() % 100) / 100.0;
    
    // Generate a random wind speed
    location.windSpeed = (rand() % 50) / 10.0;
    
    return location;
}

// A function to generate a random forecast
Forecast generateRandomForecast() {
    Forecast forecast;
    
    // Generate a random location
    forecast.location = generateRandomLocation();
    
    // Generate a random date
    char date[11];
    for (int i = 0; i < 10; i++) {
        date[i] = (rand() % 10) + '0';
    }
    date[10] = '\0';
    strcpy(forecast.date, date);
    
    // Generate a random time
    char time[6];
    for (int i = 0; i < 5; i++) {
        time[i] = (rand() % 10) + '0';
    }
    time[5] = '\0';
    strcpy(forecast.time, time);
    
    // Generate a random forecast
    char forecastText[256];
    switch (rand() % 3) {
        case 0:
            strcpy(forecastText, "Sunny");
            break;
        case 1:
            strcpy(forecastText, "Cloudy");
            break;
        case 2:
            strcpy(forecastText, "Rainy");
            break;
    }
    strcpy(forecast.forecast, forecastText);
    
    return forecast;
}

// A function to print a location
void printLocation(Location location) {
    printf("**Location:**\n");
    printf("Name: %s\n", location.name);
    printf("Latitude: %f\n", location.latitude);
    printf("Longitude: %f\n", location.longitude);
    printf("Temperature: %f\n", location.temperature);
    printf("Humidity: %f\n", location.humidity);
    printf("Wind Speed: %f\n", location.windSpeed);
    printf("\n");
}

// A function to print a forecast
void printForecast(Forecast forecast) {
    printf("**Forecast:**\n");
    printf("Location: %s\n", forecast.location.name);
    printf("Date: %s\n", forecast.date);
    printf("Time: %s\n", forecast.time);
    printf("Forecast: %s\n", forecast.forecast);
    printf("\n");
}

// A function to main the program
int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Generate a random forecast
    Forecast forecast = generateRandomForecast();
    
    // Print the forecast
    printForecast(forecast);
    
    return 0;
}