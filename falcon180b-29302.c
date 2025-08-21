//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 5
#define DAYS_IN_WEEK 7

// Define the structure of a city
typedef struct {
    char name[20];
    int temperature[DAYS_IN_WEEK];
} City;

// Function to generate random temperature for a given day
int generateRandomTemperature(int day) {
    return rand() % 31 + 1;
}

// Function to initialize a city with random temperatures for the week
void initializeCity(City* city) {
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        city->temperature[i] = generateRandomTemperature(i);
    }
}

// Function to print the weather forecast for a given city
void printWeatherForecast(City* city) {
    printf("Weather forecast for %s:\n", city->name);
    for (int i = 0; i < DAYS_IN_WEEK; i++) {
        printf("Day %d: %d degrees\n", i+1, city->temperature[i]);
    }
}

// Function to simulate weather changes over time
void simulateWeather(City* cities, int numCities) {
    for (int i = 0; i < numCities; i++) {
        for (int j = 0; j < DAYS_IN_WEEK; j++) {
            cities[i].temperature[j] += rand() % 6 - 3; // Randomly increase or decrease temperature by a few degrees
        }
    }
}

int main() {
    City cities[NUM_CITIES];

    // Initialize each city with random temperatures for the week
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].name[0] = '\0';
        initializeCity(&cities[i]);
    }

    // Print initial weather forecasts for each city
    for (int i = 0; i < NUM_CITIES; i++) {
        printf("City %d:\n", i+1);
        printWeatherForecast(&cities[i]);
    }

    // Simulate weather changes over time
    for (int i = 0; i < 4; i++) {
        simulateWeather(cities, NUM_CITIES);
        printf("\n");
        for (int j = 0; j < NUM_CITIES; j++) {
            printf("City %d:\n", j+1);
            printWeatherForecast(&cities[j]);
        }
        printf("\n");
    }

    return 0;
}