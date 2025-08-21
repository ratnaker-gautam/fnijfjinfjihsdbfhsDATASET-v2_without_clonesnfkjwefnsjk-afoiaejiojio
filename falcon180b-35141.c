//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 10
#define DAYS_IN_YEAR 365

// Define a structure for a city
typedef struct {
    char name[30];
    int temperature;
    int humidity;
    int windSpeed;
    int precipitation;
} City;

// Function for generating random weather data
void generateWeather(City *city) {
    city->temperature = rand() % 50 + 1; // Temperature in Celsius
    city->humidity = rand() % 101; // Humidity in %
    city->windSpeed = rand() % 21 + 1; // Wind speed in km/h
    city->precipitation = rand() % 101; // Precipitation in mm
}

// Function for printing weather data
void printWeather(City *city) {
    printf("City: %s\n", city->name);
    printf("Temperature: %d°C\n", city->temperature);
    printf("Humidity: %d%%\n", city->humidity);
    printf("Wind Speed: %d km/h\n", city->windSpeed);
    printf("Precipitation: %d mm\n\n", city->precipitation);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Initialize the cities
    City cities[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        generateWeather(&cities[i]);
    }

    // Simulate a year of weather
    for (int day = 1; day <= DAYS_IN_YEAR; day++) {
        for (int i = 0; i < MAX_CITIES; i++) {
            printWeather(&cities[i]);
        }
    }

    return 0;
}